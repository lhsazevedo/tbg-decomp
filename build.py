#!/usr/bin/env python3
"""Build the game or the unit-test objects.

targets:
  regular   the game from C, into build/output/tbg.bin (default), and the
            disc data files (data/) into build/output/disc/
  matching  the game from the archived asm, checked against the original binary
  test      every unit's C and archived asm, for scripts/run_tests.py;
            only the objects named, if any
  clean     remove every target's output
"""
import argparse
import hashlib
import json
import os
import platform
import re
import shutil
import signal
import subprocess
import sys
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parent
BUILD = Path("build")
# a whole matching build takes ~8 s; SHC under wibo sometimes deadlocks
TOOL_TIMEOUT = 60

# Link order. A unit is its path under src/, without the extension.
UNITS = [
    "core/010080_main",
    "core/0100bc_sound",
    "core/010e90_vibration",
    "core/010fe8_heap",
    "core/011120_asset_queues",
    "core/012324_io",
    "core/0129cc_game",
    "core/013ae8_route",
    "core/0149b0_sbinit",
    "core/1ba1c8_globals",
    "core/014a9c_tasks",
    "core/014b8c_backup",
    "core/014f54_sprite",
    "core/015034_text",
    "ui/01594c_attract",
    "ui/015ab8_title",
    "ui/016108_resgrp_free",
    "ui/01614c_replay_menu",
    "ui/016c58_prompt",
    "ui/016d2c_course_menu",
    "ui/018644_file_select",
    "ui/0193c8_vm_select",
    "ui/019e98_main_menu",
    "ui/01a148_option",
    "ui/01b19c_system_menu",
    "ui/01bb48_vm_game",
    "ui/01c980_profile_file",
    "ui/01d290_album",
    "ui/01d7fc_results",
    "ui/01e27c_practice_menu",
    "ui/01f3c0_ending",
    "ui/01fa78_hud",
    "020214_drive_cue",
    "020594_vehicle_model",
    "0206f0_intersect",
    "0207d4_vec_xz",
    "02081c_geom",
    "020914_ground_query",
    "020b6c_ground_probe",
    "02171c_tile_stream",
    "021b9c_tile_draw",
    "02239c_render_queue",
    "022464_render",
    "022bdc_bus",
    "023310_bus_init",
    "023938_bus_drive",
    "02412c_bus_line",
    "024280_bus_input",
    "024b4c_bus_camera",
    "025870_cinematic",
    "025b98_traffic_drive",
    "026710_traffic",
    "02786c_bus_draw",
    "0281ac_signal_draw",
    "028258_signal",
    "0289ac_pedestrians",
    "029868_route_arrows",
    "029acc_scene_objects",
    "02a9fc_message_box",
    "02af78_event",
    "02b2f0_grading",
    "02c884_stop",
    "02d06c_stop_draw",
    "02d19c_passenger",
    "02df3c_traffic_lookahead",
    "02e2dc_bus_collision",
    "02e400_collision",
    "02e51c_attr_query",
    "02f0c8_traffic_path_scan",
    "02f320_replay_codec",
    "scif",
    "serial_debug",
    "04ce10_line_nodes",
    "235ca0_nj_buffers",
]

# Not in the original game
EXTRA_UNITS = {"scif", "serial_debug"}

DECOMPILED_ASM_DIR = Path("asm/decompiled")
NAOMI_SRC_DIR = Path("naomi/src")

# Disc files built from data/<source>.c: (source, file name, disc folders,
# format): RAW is the linked image, NJIN frames it as a Ninja chunk.
RAW, NJIN = "raw", "njin"
S_COMMON_DIRS = ("SD_COMMON", "SN_COMMON")
W_COMMON_DIRS = ("WD_COMMON", "WN_COMMON")
O_COMMON_DIRS = ("OD_COMMON", "ON_COMMON")
COMMON_DIRS = S_COMMON_DIRS + W_COMMON_DIRS + O_COMMON_DIRS
SYSTEM_DIRS = ("SYSTEM",) + COMMON_DIRS
DATA_FILES = [
    ("COMMON/s_text", "S_TEXT.DAT", COMMON_DIRS, RAW),
    ("COMMON/w_text", "W_TEXT.DAT", COMMON_DIRS, RAW),
    ("COMMON/o_text", "O_TEXT.DAT", COMMON_DIRS, RAW),
    ("SYSTEM/album", "ALBUM.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/album_parts", "ALBUM_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/busstop", "BUSSTOP.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/busstop_parts", "BUSSTOP_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/common", "COMMON.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/common_parts", "COMMON_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/corse_parts", "CORSE_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/course", "COURSE.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/ending", "ENDING.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/ending_parts", "ENDING_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/load_parts", "LOAD_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/loading", "LOADING.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/mark", "MARK.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/mark2", "MARK2.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/mark_parts", "MARK_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/mark_parts2", "MARK_PARTS2.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/menu", "MENU.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/menu_parts", "MENU_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/practice01", "PRACTICE01.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/practice01_parts", "PRACTICE01_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/practice02", "PRACTICE02.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/practice02_parts", "PRACTICE02_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof01", "PROF01.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof01_parts", "PROF01_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof02", "PROF02.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof02_parts", "PROF02_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof03", "PROF03.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof03_parts", "PROF03_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof04", "PROF04.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof04_parts", "PROF04_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof05", "PROF05.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof05_parts", "PROF05_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof06", "PROF06.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof06_parts", "PROF06_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof07", "PROF07.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/prof07_parts", "PROF07_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/title", "TITLE.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/title_parts", "TITLE_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/vms", "VMS.DAT", SYSTEM_DIRS, RAW),
    ("SYSTEM/vms_parts", "VMS_PARTS.DAT", SYSTEM_DIRS, RAW),
    ("S_COMMON/sd_mac_cpu1", "SD_MAC_CPU1.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sd_mac_cpu2", "SD_MAC_CPU2.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sd_mac_cpu3", "SD_MAC_CPU3.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sd_mac_hum_g0", "SD_MAC_HUM_G0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sd_se_sn_mac_hum_m0", "SD_MAC_HUM_M0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/se_mac_cpu1", "SE_MAC_CPU1.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/se_mac_cpu2", "SE_MAC_CPU2.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/se_mac_cpu3", "SE_MAC_CPU3.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/se_mac_hum_g0", "SE_MAC_HUM_G0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sd_se_sn_mac_hum_m0", "SE_MAC_HUM_M0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sn_mac_cpu1", "SN_MAC_CPU1.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sn_mac_cpu2", "SN_MAC_CPU2.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sn_mac_cpu3", "SN_MAC_CPU3.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sn_mac_hum_g0", "SN_MAC_HUM_G0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sd_se_sn_mac_hum_m0", "SN_MAC_HUM_M0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/so_mac_signal", "SO_MAC_SIGNAL.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sp_mac_cpu", "SP_MAC_CPU.DAT", S_COMMON_DIRS, RAW),
    ("COMMON/sp_wp_op_mac_hum_g0", "SP_MAC_HUM_G0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sp_mac_hum_g1", "SP_MAC_HUM_G1.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sp_mac_hum_g2", "SP_MAC_HUM_G2.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sp_mac_hum_m0", "SP_MAC_HUM_M0.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sp_mac_hum_m1", "SP_MAC_HUM_M1.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sp_mac_hum_m2", "SP_MAC_HUM_M2.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/sp_mac_signal", "SP_MAC_SIGNAL.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/s_mac_signal", "S_MAC_SIGNAL.DAT", S_COMMON_DIRS, RAW),
    ("S_COMMON/alta_roppon_ani", "ALTA_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/bicp_ani", "BICP_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/chintai_tousousin_ani", "CHINTAI_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/chin_tss_ani_d", "CHIN_ANI_D.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/ep_ani", "EP_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/jinro_ani", "JINRO_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/jinro_ani_d", "JINRO_ANI_D.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/jumbo_ani", "JUMBO_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/keisityo_ani", "KEISITYO_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/kei_ani_d", "KEI_ANI_D.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/oda_ani", "ODA_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/alta_roppon_ani", "ROPPON_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/sakura_ani", "SAKURA_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/simei_ani", "SIMEI_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/tokei_ani", "TOKEI_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/chintai_tousousin_ani", "TOUSOUSIN_ANI.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/chin_tss_ani_d", "TSS_ANI_D.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/ydbs_ani1", "YDBS_ANI1.BAD", S_COMMON_DIRS, RAW),
    ("S_COMMON/ydbs_ani2", "YDBS_ANI2.BAD", S_COMMON_DIRS, RAW),
    ("W_COMMON/wd_mac_cpu1", "WD_MAC_CPU1.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wd_mac_cpu2", "WD_MAC_CPU2.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wd_mac_cpu3", "WD_MAC_CPU3.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wd_we_mac_hum_g0", "WD_MAC_HUM_G0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wd_mac_hum_m0", "WD_MAC_HUM_M0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/we_mac_cpu1", "WE_MAC_CPU1.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/we_mac_cpu2", "WE_MAC_CPU2.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/we_mac_cpu3", "WE_MAC_CPU3.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wd_we_mac_hum_g0", "WE_MAC_HUM_G0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/we_mac_hum_m0", "WE_MAC_HUM_M0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wn_mac_cpu1", "WN_MAC_CPU1.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wn_mac_cpu2", "WN_MAC_CPU2.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wn_mac_cpu3", "WN_MAC_CPU3.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wn_mac_hum_g0", "WN_MAC_HUM_G0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wn_mac_hum_m0", "WN_MAC_HUM_M0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wo_mac_signal", "WO_MAC_SIGNAL.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wp_mac_cpu1", "WP_MAC_CPU1.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wp_mac_cpu2", "WP_MAC_CPU2.DAT", W_COMMON_DIRS, RAW),
    ("COMMON/sp_wp_op_mac_hum_g0", "WP_MAC_HUM_G0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wp_mac_hum_g1", "WP_MAC_HUM_G1.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wp_mac_hum_m0", "WP_MAC_HUM_M0.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wp_mac_hum_m1", "WP_MAC_HUM_M1.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/wp_mac_signal", "WP_MAC_SIGNAL.DAT", W_COMMON_DIRS, RAW),
    ("W_COMMON/w_mac_signal", "W_MAC_SIGNAL.DAT", W_COMMON_DIRS, RAW),
    ("O_COMMON/od_mac_cpu1", "OD_MAC_CPU1.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/od_mac_cpu2", "OD_MAC_CPU2.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/od_mac_cpu3", "OD_MAC_CPU3.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/od_mac_hum_g0", "OD_MAC_HUM_G0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/od_oe_mac_hum_m0", "OD_MAC_HUM_M0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/oe_mac_cpu1", "OE_MAC_CPU1.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/oe_mac_cpu2", "OE_MAC_CPU2.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/oe_mac_cpu3", "OE_MAC_CPU3.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/oe_mac_hum_g0", "OE_MAC_HUM_G0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/od_oe_mac_hum_m0", "OE_MAC_HUM_M0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/on_mac_cpu1", "ON_MAC_CPU1.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/on_mac_cpu2", "ON_MAC_CPU2.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/on_mac_cpu3", "ON_MAC_CPU3.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/on_mac_hum_g0", "ON_MAC_HUM_G0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/on_mac_hum_m0", "ON_MAC_HUM_M0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/oo_mac_signal", "OO_MAC_SIGNAL.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/op_mac_cpu1", "OP_MAC_CPU1.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/op_mac_cpu2", "OP_MAC_CPU2.DAT", O_COMMON_DIRS, RAW),
    ("COMMON/sp_wp_op_mac_hum_g0", "OP_MAC_HUM_G0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/op_mac_hum_m0", "OP_MAC_HUM_M0.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/o_op_mac_signal", "OP_MAC_SIGNAL.DAT", O_COMMON_DIRS, RAW),
    ("O_COMMON/o_op_mac_signal", "O_MAC_SIGNAL.DAT", O_COMMON_DIRS, RAW),
    ("S_COMMON/o_attr_bus", "O_ATTR_BUS.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sd_machi_x", "SD_MACHI_X.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sd_road_x", "SD_ROAD_X.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sd_shadow_x", "SD_SHADOW_X.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sd_uv_x", "SD_UV_X.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sn_machi_x", "SN_MACHI_X.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sn_shadow_x", "SN_SHADOW_X.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sp_attr_mark1", "SP_ATTR_MARK1.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sp_attr_mark2", "SP_ATTR_MARK2.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/sp_attr_mark3", "SP_ATTR_MARK3.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_atari_bus", "S_ATARI_BUS.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_atari_cpu", "S_ATARI_CPU.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_atari_hum", "S_ATARI_HUM.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_attr_bus", "S_ATTR_BUS.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_attr_cpu", "S_ATTR_CPU.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_attr_mark", "S_ATTR_MARK.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_line_bus", "S_LINE_BUS.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_line_cpu", "S_LINE_CPU.DAT", S_COMMON_DIRS, NJIN),
    ("S_COMMON/s_line_hum", "S_LINE_HUM.DAT", S_COMMON_DIRS, NJIN),
    ("W_COMMON/wd_machi_x", "WD_MACHI_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wd_road_x", "WD_ROAD_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wd_wn_shadow_x", "WD_SHADOW_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wd_uv00_uv_x", "WD_UV00_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wd_uv01_x", "WD_UV01_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wd_uv00_uv_x", "WD_UV_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wn_machi_x", "WN_MACHI_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wd_wn_shadow_x", "WN_SHADOW_X.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wp_attr_mark1", "WP_ATTR_MARK1.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/wp_attr_mark2", "WP_ATTR_MARK2.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_atari_bus", "W_ATARI_BUS.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_atari_cpu", "W_ATARI_CPU.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_atari_hum", "W_ATARI_HUM.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_attr_bus", "W_ATTR_BUS.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_attr_cpu", "W_ATTR_CPU.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_attr_mark", "W_ATTR_MARK.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_line_bus", "W_LINE_BUS.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_line_cpu", "W_LINE_CPU.DAT", W_COMMON_DIRS, NJIN),
    ("W_COMMON/w_line_hum", "W_LINE_HUM.DAT", W_COMMON_DIRS, NJIN),
    ("O_COMMON/od_machi_x", "OD_MACHI_X.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/od_road_x", "OD_ROAD_X.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/od_on_shadow_x", "OD_SHADOW_X.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/od_uv1_x", "OD_UV1_X.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/od_uv2_x", "OD_UV2_X.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/on_machi_x", "ON_MACHI_X.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/od_on_shadow_x", "ON_SHADOW_X.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/op_attr_mark1", "OP_ATTR_MARK1.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/op_attr_mark2", "OP_ATTR_MARK2.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_atari_bus", "O_ATARI_BUS.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_atari_cpu", "O_ATARI_CPU.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_atari_hum", "O_ATARI_HUM.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_attr_bus", "O_ATTR_BUS.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_attr_cpu", "O_ATTR_CPU.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_attr_mark", "O_ATTR_MARK.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_line_bus", "O_LINE_BUS.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_line_cpu", "O_LINE_CPU.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/o_line_hum", "O_LINE_HUM.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/s_attr_cpu", "S_ATTR_CPU.DAT", O_COMMON_DIRS, NJIN),
    ("O_COMMON/s_line_cpu", "S_LINE_CPU.DAT", O_COMMON_DIRS, NJIN),
]

# NAOMI link order of the game objects (the libraries' is in
# build/lnk_naomi.sub): the DC units it shares, and its own in naomi/asm
# (naomi/<NAOMI address>_<the DC unit it replaces>; the NAOMI Library's
# under naomi/lib/nl/)
NAOMI_UNITS = [
    "naomi/020000_header",
    "naomi/021000_startup",
    "core/010080_main",
    "core/0100bc_sound",
    "core/010e90_vibration",
    "core/010fe8_heap",
    "core/011120_asset_queues",
    "naomi/023468_io",
    "core/0129cc_game",
    "core/013ae8_route",
    "core/0149b0_sbinit",
    "core/1ba1c8_globals",
    "core/014a9c_tasks",
    "core/014b8c_backup",
    "core/014f54_sprite",
    "naomi/0275ac_quad_sprite",
    "core/015034_text",
    "ui/01594c_attract",
    "naomi/028ce4_title",
    "ui/016108_resgrp_free",
    "ui/01614c_replay_menu",
    "ui/01b19c_system_menu",
    "ui/01bb48_vm_game",
    "ui/01c980_profile_file",
    "ui/01d290_album",
    "ui/016c58_prompt",
    "ui/016d2c_course_menu",
    "ui/018644_file_select",
    "ui/0193c8_vm_select",
    "ui/019e98_main_menu",
    "ui/01a148_option",
    "ui/01d7fc_results",
    "ui/01e27c_practice_menu",
    "ui/01f3c0_ending",
    "ui/01fa78_hud",
    "020214_drive_cue",
    "020594_vehicle_model",
    "0206f0_intersect",
    "0207d4_vec_xz",
    "02081c_geom",
    "020914_ground_query",
    "020b6c_ground_probe",
    "02171c_tile_stream",
    "021b9c_tile_draw",
    "02239c_render_queue",
    "022464_render",
    "022bdc_bus",
    "023310_bus_init",
    "023938_bus_drive",
    "02412c_bus_line",
    "024280_bus_input",
    "024b4c_bus_camera",
    "025870_cinematic",
    "025b98_traffic_drive",
    "026710_traffic",
    "02786c_bus_draw",
    "0281ac_signal_draw",
    "028258_signal",
    "0289ac_pedestrians",
    "029868_route_arrows",
    "029acc_scene_objects",
    "02a9fc_message_box",
    "02af78_event",
    "02b2f0_grading",
    "02c884_stop",
    "02d06c_stop_draw",
    "02d19c_passenger",
    "02df3c_traffic_lookahead",
    "02e2dc_bus_collision",
    "02e400_collision",
    "02e51c_attr_query",
    "02f0c8_traffic_path_scan",
    "02f320_replay_codec",
    "04ce10_line_nodes",
    "235ca0_nj_buffers",
    "naomi/lib/nl/0474b0_cart",
    "naomi/lib/nl/0475c4",
    "naomi/lib/nl/049b60_coin",
    "naomi/lib/nl/049d8c_jvs",
]


class Sdk(NamedTuple):
    """Where an SDK keeps its tools and headers, from its root ($env)."""
    env: str
    tools: str
    elf2bin: str
    includes: tuple


SDKS = {
    "1.55J": Sdk("DC_SDK", "shc/bin", "bin", ("shc/include", "shinobi/include")),
    "R10.1": Sdk("DC_SDK_R10_1", "UtlDevHitachi", "UtlDevHitachi", ("Include/SHC", "Include")),
    # NAOMI SDK's libwin/: libraries only, which the NAOMI link names
    "NAOMI": Sdk("NAOMI_SDK", None, None, ("include",)),
}


def sdk_root(name):
    """An SDK's root, relative to the repo (lnk rejects '-' in paths; none
    above the repo count)."""
    env = SDKS[name].env
    root = os.environ.get(env)
    if not root:
        sys.exit(f"{env} is not set; point it at the {name} SDK")
    try:
        root = Path(os.path.relpath(root))
    except ValueError:  # Windows, SDK on another drive
        root = Path(os.path.abspath(root))
    if "-" in str(root):
        sys.exit(f"SDK path {root} contains '-', which lnk rejects; "
                 "rename it or symlink the SDK to a path without one")
    return root


class Version(NamedTuple):
    define: str                 # the VERSION macro's value
    sha1: str                   # of the matching build's binary
    sdk: str
    load: int                   # the binary's load address
    template: str               # the link subcommands, in build/
    units: list                 # the game objects' link order
    end: int = None             # the image's end, when past the linked data
    asm: Path = None            # its own units' asm (units naomi/<name>); the ones not
                                # in units are library objects the template places
    test_asm: Path = None       # the asm the unit tests run against, besides the C


VERSIONS = {
    "orig": Version("VERSION_ORIG", "a6df9e0de39b2d11e9339aef915d20e35763ec81",  # V1.003
                    "1.55J", 0x8C010000, "lnk_template.sub", UNITS,
                    test_asm=DECOMPILED_ASM_DIR),
    "reva": Version("VERSION_REVA", "f9794ad94564e78e35909bdde03221d3af3efd62",  # V2.000
                    "1.55J", 0x8C010000, "lnk_template.sub", UNITS),
    # epr-23468a.ic22 0x0..0xF9B00, the main program
    "naomi": Version("VERSION_NAOMI", "556049ceba78d793e463bfc77f5102244e701522",
                     "R10.1", 0x8C020000, "lnk_naomi.sub", NAOMI_UNITS,
                     end=0x8C119B00, asm=Path("naomi/asm"),
                     test_asm=Path("naomi/asm/matched")),
}
ASMSH_FLAGS = ["-cpu=sh4", "-endian=little", "-sjis"]

# shc/asmsh `file(line) : NNNN (W) message`
COMPILER_MESSAGE_REGEX = re.compile(rb"\(\d+\) : \d+ \([IW]\) ")
# lnk `** NNN MESSAGE`
LINKER_MESSAGE_REGEX = re.compile(rb"^\*\* ")


def find_tool(name):
    """Prefer the copy scripts/install_tools.py downloaded."""
    local = BUILD / "tools" / name
    if local.exists():
        return str(local)
    found = shutil.which(name)
    if not found:
        sys.exit(f"{name} not found; run scripts/install_tools.py")
    return found


class Wibo:
    """Runs the Windows SDK tools through wibo."""

    def __init__(self):
        self.wibo = find_tool("wibo")

    def paths(self, *paths):
        """Host paths as the SDK tools see them."""
        out = subprocess.run([self.wibo, "path", "-w", *map(str, paths)],
                             capture_output=True, text=True, check=True)
        return out.stdout.splitlines()

    def command(self, exe):
        return [self.wibo, str(exe)]

    def kill(self, proc):
        # SHC's passes are wibo children in the same session
        os.killpg(proc.pid, signal.SIGKILL)


class Windows:
    """Runs the SDK tools directly."""

    def paths(self, *paths):
        return [str(p) for p in paths]

    def command(self, exe):
        return [str(exe)]

    def kill(self, proc):
        proc.kill()


PLATFORMS = {"Linux": Wibo, "Darwin": Wibo, "Windows": Windows}


class Toolchain:
    def __init__(self, host, verbose, listing, sdk="1.55J"):
        self.sdk = SDKS[sdk]
        self.root = sdk_root(sdk)
        self.host = host
        self.verbose = verbose
        self.listing = listing
        self.warnings = 0
        tmp = BUILD / "tmp"
        tmp.mkdir(parents=True, exist_ok=True)
        self.win_root, win_tmp = host.paths(self.root, tmp)
        p = lambda sub: self.win_root + "\\" + backslashes(sub)
        self.env = dict(
            os.environ,
            KATANA_SDK_DIR=self.win_root,
            SHC_BIN=p(self.sdk.tools),
            SHC_LIB=p(self.sdk.tools),
            SHC_INC=",".join(map(p, self.sdk.includes)),
            SHC_TMP=win_tmp,
        )

    def run(self, label, exe, *args):
        """Show only the tool's messages, unless it fails. A pass with no
        `label` repeats an earlier one's messages, so shows none."""
        cmd = self.host.command(self.root / exe) + list(args)
        if self.verbose:
            print(" ".join(cmd), flush=True)
        elif label:
            print(label, flush=True)
        proc = subprocess.Popen(cmd, env=self.env, start_new_session=True,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        try:
            stdout, _ = proc.communicate(timeout=TOOL_TIMEOUT)
        except subprocess.TimeoutExpired:
            self.host.kill(proc)
            proc.communicate()
            sys.exit(f"{Path(exe).stem} hung for {TOOL_TIMEOUT} s on: {' '.join(args)}")
        out = sys.stdout.buffer
        if self.verbose or proc.returncode != 0:
            out.write(stdout)
            out.flush()
            if proc.returncode != 0:
                sys.exit(f"{Path(exe).stem} failed")
            return
        if not label:
            return
        prev = b""
        for line in stdout.replace(b"\r", b"").splitlines():
            if COMPILER_MESSAGE_REGEX.search(line) or LINKER_MESSAGE_REGEX.match(line):
                # lnk runs each subcommand as it echoes it
                if prev.startswith(b": "):
                    out.write(prev + b"\n")
                out.write(line + b"\n")
                if b"(I)" not in line:
                    self.warnings += 1
            prev = line
        out.flush()

    def summary(self):
        warnings = self.warnings
        if warnings:
            print(f"{warnings} warning{'s' if warnings > 1 else ''}")

    def asmsh(self, src, obj, defines=(), debug=True):
        """`debug` embeds the symbols, but stops asmsh at line 65536."""
        flags = [f"-define={d}=1" for d in defines] + ASMSH_FLAGS
        if debug:
            flags.append("-debug")
        self.run(f"asmsh {src}", self.tool("asmsh"), backslashes(src),
                 f"-object={backslashes(obj)}", *flags)

    def shc(self, src, obj, sub, defines=(), asm=False):
        """With `asm`, `obj` is assembly."""
        flags = [f"-sub={sub}"]
        if defines:
            flags.append("-define=" + ",".join(defines))
        code = ["-code=asm"] if asm else []
        self.run(f"shc {src}", self.tool("shc"), backslashes(src), *code,
                 f"-object={backslashes(obj)}", *flags)
        if self.listing and not asm:
            self.run(None, self.tool("shc"), backslashes(src), "-code=asm",
                     f"-object={backslashes(obj)}.src", *flags)

    def tool(self, name):
        return f"{self.sdk.tools}/{name}.exe"

    def link(self, objs, out, template="lnk_template.sub", placed=None):
        """`objs` fill @INPUTS@; `placed` maps the units the template names
        (`@<unit>@`) to their objects."""
        sub = out / "lnk.sub"
        inputs = "".join(f"input {backslashes(o)}\n" for o in objs)
        text = (BUILD / template).read_text()
        text = text.replace("@DC_SDK@", self.win_root)
        # another SDK's library: @SDK:<SDKS key>@
        roots = {k: self.host.paths(sdk_root(k))[0] for k in set(TEMPLATE_SDK.findall(text))}
        text = TEMPLATE_SDK.sub(lambda m: roots[m[1]], text)
        text = text.replace("@OUTPUT@", backslashes(out))
        text = TEMPLATE_UNIT.sub(lambda m: backslashes(placed[m[1]]), text)
        sub.write_text(text.replace("@INPUTS@\n", inputs))
        self.run(f"lnk {sub}", self.tool("lnk"), f"-sub={backslashes(sub)}")

    def elf2bin(self, elf, load=0x8C010000, end=None):
        extent = ["-e", f"{end:x}"] if end else []
        self.run(f"elf2bin {elf}", f"{self.sdk.elf2bin}/elf2bin.exe", "-s", f"{load:x}",
                 *extent, backslashes(elf))


def backslashes(p):
    return str(p).replace("/", "\\")


def fresh(out):
    shutil.rmtree(out, ignore_errors=True)


def obj_path(out, src):
    obj = out / src.with_suffix(".obj")
    obj.parent.mkdir(parents=True, exist_ok=True)
    return obj


def output_dir(name, version):
    """The original's outputs keep their plain names."""
    return BUILD / (name if version == "orig" else f"{name}_{version}")


def version_define(version):
    return f"VERSION={VERSIONS[version].define}"


def c_source(unit):
    """A naomi/[lib/<library>/]<NAOMI address>_<DC unit> unit's C is its naomi/src
    file (same path) or, if it has none, the DC unit's source."""
    if unit.startswith("naomi/"):
        path = unit.removeprefix("naomi/")
        own = NAOMI_SRC_DIR / f"{path}.c"
        dc_name = Path(path).name.partition("_")[2]
        shared = [u for u in UNITS if dc_name and Path(u).name.partition("_")[2] == dc_name]
        if own.exists() or not shared:
            return own
        unit = shared[0]
    return Path("src") / f"{unit}.c"


TEMPLATE_UNIT = re.compile(r"@(naomi/[\w/]+)@")
TEMPLATE_SDK = re.compile(r"@SDK:([\w.]+)@")


def library_units(version):
    """The units the link template places among the SDK's objects, in its order."""
    return TEMPLATE_UNIT.findall((BUILD / VERSIONS[version].template).read_text())


def matching_source(unit, version):
    """The asm a unit's matching build assembles, or None for its C."""
    if unit.startswith("naomi/"):
        src = VERSIONS[version].asm / f"{unit.removeprefix('naomi/')}.src"
    else:
        src = DECOMPILED_ASM_DIR / f"{Path(unit).name}.src"
    return src if src.exists() else None


def matching_defines(version):
    """Also read by the matching study's tools."""
    return ["__SHC__", "MATCHING", version_define(version)]


def build_regular(sdk, args):
    out = output_dir("output", args.version)
    fresh(out)
    defines = ["__SHC__", version_define(args.version)]
    if args.serial_debug:
        defines.append("SERIAL_DEBUG")
    if args.debug_menu:
        defines.append("DEBUG_MENU")
    if args.lang == "en":
        defines.append("GAME_LANG_EN")
    if args.log_level:
        defines.append(f"DEBUG_LEVEL=LOG_LEVEL_{args.log_level}")

    objs = []
    for unit in UNITS:
        src = c_source(unit)
        obj = obj_path(out, src)
        sdk.shc(src, obj, BUILD / "shc.sub", defines)
        objs.append(obj)
    sdk.link(objs, out)
    sdk.elf2bin(out / "tbg.elf")
    build_data(sdk, out)
    sdk.summary()
    banner("Project built :)")


def build_data(sdk, out):
    """Into <out>/disc/, as the original's were made: every object 4-aligned,
    linked at 0."""
    for source, name, dirs, fmt in DATA_FILES:
        src = Path("data") / f"{source}.c"
        obj = obj_path(out, src)
        asm = obj.with_suffix(".src")
        sdk.shc(src, asm, BUILD / "shc_data.sub", asm=True)
        align_data(asm)
        sdk.asmsh(asm, obj, debug=False)
        work = obj.with_suffix("")
        work.mkdir(exist_ok=True)
        sdk.link([obj], work, "lnk_data.sub")
        sdk.elf2bin(work / "data.elf", load=0)
        image = (work / "data.bin").read_bytes()
        if fmt == NJIN:
            image = njin(image, obj)
        for d in dirs:
            path = out / "disc" / d / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(image)


def njin(body, obj):
    """`NJIN` + size + body, then `POF0` + size + the offsets of its pointers:
    deltas in longwords, big-endian 0x40|n, 0x80nn or 0xC0nnnnnn, zero-padded
    to 4 (the SDK's SEGA Library User's Guide, libusers.pdf, App. C)."""
    out = subprocess.run([find_tool("sh4objtest"), "inspect", "--format=json", str(obj)],
                         capture_output=True, text=True, check=True).stdout
    (section,) = json.loads(out)["sections"]
    if section["externalRelocations"]:
        sys.exit(f"{obj}: an NJIN file can't import")
    pof = bytearray()
    prev = 0
    for slot in sorted(r["address"] for r in section["internalRelocations"]):
        n = (slot - prev) // 4
        prev = slot
        if n < 0x40:
            pof += bytes([0x40 | n])
        elif n < 0x4000:
            pof += (0x8000 | n).to_bytes(2, "big")
        else:
            pof += (0xC0000000 | n).to_bytes(4, "big")
    pof += bytes(-len(pof) % 4)
    size = lambda b: len(b).to_bytes(4, "little")
    return b"NJIN" + size(body) + body + b"POF0" + size(pof) + pof


ASM_SECTION = re.compile(r"^\s+\.SECTION\s+(\w+)", re.M)
ASM_RES = re.compile(r"^\s+\.RES\.[BWL]\s+\d+\n", re.M)
ASM_LABEL = re.compile(r"^(_\w+|L\d+):", re.M)
ASM_END = re.compile(r"^\s+\.END\b", re.M)
ALIGN_4 = "          .ALIGN      4\n"


def align_data(asm):
    """4-aligns every object in SHC's assembly of a data file. Its `.RES`es pad
    for its own packing, so they go."""
    text = asm.read_text(encoding="shift_jis")
    sections = ASM_SECTION.findall(text)
    if sections != ["D"]:
        sys.exit(f"{asm}: a data file is one section D, not {sections}")
    text = ASM_RES.sub("", text)
    text = ASM_LABEL.sub(lambda m: ALIGN_4 + m[0], text)
    text = ASM_END.sub(lambda m: ALIGN_4 + m[0], text)
    asm.write_text(text, encoding="shift_jis")


def build_matching(sdk, args):
    out = output_dir("output_matching", args.version)
    fresh(out)
    defines = matching_defines(args.version)
    version = VERSIONS[args.version]
    objs = {}
    for unit in version.units + library_units(args.version):
        if unit in EXTRA_UNITS:
            continue
        src = matching_source(unit, args.version)
        if src:
            obj = obj_path(out, src)
            sdk.asmsh(src, obj, ["MATCHING"])
        else:
            src = c_source(unit)
            obj = obj_path(out, src)
            sdk.shc(src, obj, BUILD / "shc_matching.sub", defines)
        objs[unit] = obj
    sdk.link([objs[u] for u in version.units if u in objs], out, version.template, objs)
    sdk.elf2bin(out / "tbg.elf", version.load, version.end)
    sdk.summary()

    sha1 = hashlib.sha1((out / "tbg.bin").read_bytes()).hexdigest()
    if sha1 != version.sha1:
        banner("Oops, build differs :/")
        sys.exit(1)
    banner("Yay! Build matches :)")


def build_test(sdk, args):
    """The C, and the asm the tests also run it against: the original's
    asm/decompiled (a unit its matching build compiles from C is tested
    against the C alone), NAOMI's naomi/asm/matched, plus the naomi/asm of a
    NAOMI unit whose C is still being decompiled."""
    version = VERSIONS[args.version]
    out = output_dir("output_test", args.version)
    c_srcs = sorted(Path("src").rglob("*.c"))
    asm_srcs = sorted(version.test_asm.rglob("*.src"))
    if version.asm:
        c_srcs += sorted(NAOMI_SRC_DIR.rglob("*.c"))
        asm_srcs += [matching_source(u, args.version)
                     for u in version.units + library_units(args.version)
                     if u.startswith("naomi/") and c_source(u).exists()
                     and matching_source(u, args.version)]
    if args.objects:
        wanted = set(args.objects)
        known = {obj_path(out, s).resolve() for s in asm_srcs + c_srcs}
        if unknown := wanted - known:
            sys.exit(f"not a test object of {args.version}: {', '.join(map(str, sorted(unknown)))}")
        asm_srcs = [s for s in asm_srcs if obj_path(out, s).resolve() in wanted]
        c_srcs = [s for s in c_srcs if obj_path(out, s).resolve() in wanted]
    else:
        fresh(out)
    for src in asm_srcs:
        sdk.asmsh(src, obj_path(out, src), ["UNIT_TESTING"])
    for src in c_srcs:
        sdk.shc(src, obj_path(out, src), BUILD / "shc_testing.sub",
                ["__SHC__", "UNIT_TESTING", version_define(args.version)])
    sdk.summary()


def banner(msg):
    line = "=" * len(msg)
    print(f"{line}\n{msg}\n{line}")


def clean():
    for version in VERSIONS:
        for out in ("output", "output_matching", "output_test"):
            fresh(output_dir(out, version))


def main():
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("target", nargs="?", default="regular",
                        choices=["regular", "matching", "test", "clean"],
                        metavar="target", help="see targets above")
    parser.add_argument("objects", nargs="*", help="test only: the objects to build")
    parser.add_argument("-v", "--verbose", action="store_true",
                        help="show the full tool commands and their output")
    parser.add_argument("--listing", action="store_true",
                        help="also write each C unit's compiled asm to <obj>.src")
    parser.add_argument("--version", choices=VERSIONS, default="orig",
                        help="game version (default: orig, V1.003; reva is V2.000, "
                             "no unit tests; naomi is the arcade release, no regular "
                             "build)")
    regular = parser.add_argument_group("regular build options")
    regular.add_argument("--serial-debug", action="store_true",
                       help="enable serial logging")
    regular.add_argument("--log-level", metavar="LEVEL",
                       help="override the serial log level (default INFO); "
                            "see the LOG_LEVEL_* constants")
    regular.add_argument("--debug-menu", action="store_true",
                       help="boot straight into the unused debug menu")
    regular.add_argument("--lang", choices=["ja", "en"], default="ja",
                       help="game language (default: ja, the original)")
    args = parser.parse_intermixed_args()

    if args.target != "regular" and (args.serial_debug or args.log_level
                                   or args.debug_menu or args.lang != "ja"):
        parser.error("build options only apply to the regular build")
    if args.objects and args.target != "test":
        parser.error("only the test target builds named objects")
    if args.target == "test" and not VERSIONS[args.version].test_asm:
        parser.error(f"{args.version} has no unit tests")
    if args.target == "regular" and args.version == "naomi":
        parser.error("naomi has only the matching build")

    args.objects = [Path(o).resolve() for o in args.objects]
    os.chdir(ROOT)
    if args.target == "clean":
        clean()
        return
    sdk = Toolchain(PLATFORMS[platform.system()](), args.verbose, args.listing,
                    VERSIONS[args.version].sdk)
    {"regular": build_regular, "matching": build_matching, "test": build_test}[args.target](sdk, args)


if __name__ == "__main__":
    main()
