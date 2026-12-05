/* 8c1ba1c8 */
#include "1ba1c8_globals.h"

/* =======================
 * Non-initialized Globals
 * =======================
 */

void* var_busFont_8c1ba1c8;
PlayerProgress var_progress_8c1ba1cc;
int var_runEventFlags_8c1ba2b4;
int var_eventFlagsSnapshot_8c1ba2b8[5];
int var_profileFlagsSnapshot_8c1ba2cc[5];
void* var_saveBuf_8c1ba2e0;
BUS_BACKUPFILEHEADER var_backupFileHeader_8c1ba2e4;
void* var_vmuIconFileBuf_8c1ba344;
void* var_backupFileImageBuf_8c1ba348;
Uint32 var_selectedVm_8c1ba34c;
int var_saveSlot_8c1ba350;
Uint32 var_vibport_8c1ba354;
PDS_PERIPHERAL *var_peripheral_8c1ba358;
PDS_PERIPHERAL var_peripherals_8c1ba35c;
PDS_PERIPHERAL var_8c1ba390;
int* var_demoBuf_8c1ba3c4;
Task var_tasks_8c1ba3c8[17];
Task var_tasks_8c1ba5e8[17];
Task var_tasks_8c1ba808[33];
Task var_tasks_8c1bac28[65];
Task var_tasks_8c1bb448[33];
CurrentCourse var_currentCourse_8c1bb868;
int var_runReportPending_8c1bb8b8;
int var_runWasPractice_8c1bb8bc;
int var_shouldShowFreeRunIntro_8c1bb8c0;
int var_titleActive_8c1bb8c4;
int var_driveMode_8c1bb8c8;
int var_pauseActive_8c1bb8cc;
enum PLAY_MODE var_playMode_8c1bb8d0;
int var_isAttractDemo_8c1bb8d4;
int var_demoIndex_8c1bb8d8;
int var_runSucceeded_8c1bb8dc;
int var_firstRunOfCourse_8c1bb8e0;
int var_passengerCount_8c1bb8e4;
int var_eventCount_8c1bb8e8;
int var_worstPenaltyMsgSet_8c1bb8ec;
int var_worstPenaltyDelta_8c1bb8f0;
int var_penaltyCount_8c1bb8f4;
Uint8 var_award_8c1bb8f8;
int var_gameMode_8c1bb8fc;
int var_cutsceneActive_8c1bb900;
NJS_CAMERA var_camera_8c1bb904;
NJS_CAMERA var_mirrorCamera_8c1bb944;
NJS_CAMERA var_cabinCamera_8c1bb984;
char var_8c1bb9c4[12];
BusState var_busState_8c1bb9d0;
Vehicle *var_playerBus_8c1bbd9c;
float var_nightLightIntensityStep_8c1bbda0[2];
float var_nightLightIntensityOff_8c1bbda8[2];
float var_nightLightIntensityOn_8c1bbdb0[2];
float var_nightLightColorStep_8c1bbdb8[3];
float var_nightLightColorOff_8c1bbdc4[3];
float var_nightLightColorOn_8c1bbdd0[3];
ModelSlot var_routeModelSlots_8c1bbddc[0x20];
ModelSlot var_pedestrianAssets_8c1bbfdc[0x41];
LoadedModel *var_routeModels_8c1bc3ec;
LoadedModel *var_segmentModels_8c1bc3f0;
LoadedModel *var_trafficModels_8c1bc3f4;
#ifndef NAOMI_USE_ARCADE_LOADING_SCREEN
ResourceGroup var_loadingResourceGroup_8c1bc3f8;
#endif
TextBox *var_messageTextBoxes_8c1bc404[2];
int var_messageTextBoxIndex_8c1bc40c;
NJS_MOTION* var_busDoorMotion_8c1bc410;
void* var_busDoorShape_8c1bc414;
NJS_TEXLIST *var_markTexlist_8c1bc418;
void* var_markPartsDat_8c1bc41c;
void* var_markDat_8c1bc420;
NJS_TEXLIST *var_busStopTexlist_8c1bc424;
void* var_busstopPartsDat_8c1bc428;
void* var_busstopDat_8c1bc42c;
NJS_TEXLIST *var_frontTexlist_8c1bc430;
void *var_frontNj_8c1bc434;
NJS_TEXLIST *var_interiorTexlist_8c1bc438;
void *var_interiorNj_8c1bc43c;
void* var_fuuTexlist_8c1bc440;
void* var_fuuNj_8c1bc444;
NJS_MOTION* var_fuuNjm_8c1bc448;
float var_fuuFrame_8c1bc44c;
float var_fuuLastFrame_8c1bc450;
void* var_vmGameBuf_8c1bc454;
float var_crossingIntersectPoint_8c1bc458;
float var_crossingIntersectPointZ_8c1bc45c;
NJS_POINT3 var_groundQueryPoint_8c1bc460;
NJS_MATRIX var_scratchMatrix_8c1bc46c;

#ifdef NAOMI_ADD_RELINE_BUS
int var_relining_8c1d8d1c;
#endif
#ifdef NAOMI_ADD_ATTRACT_GUIDE
CreditInfo var_creditInfo_8c1d8d20;
#endif
#if defined(NAOMI_ADD_SEGMENT_START_CARDS) || defined(NAOMI_ADD_HUD_OVERLAY) || defined(NAOMI_LOAD_BOOT_ASSETS)
ResourceGroup var_8c1d8d8c;
#endif
