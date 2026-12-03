<?php

// Paths are relative to this file: NAOMI's own tests are under naomi/tests/,
// the shared units' under ../tests/.
return [
    'callBlocklist' => ['/LAB_/', '/^L\d+$/', '/^caseD_/'],
    'sourcePaths' => [
        // Where the compiler saw src/: wibo puts the host root at Z:
        (DIRECTORY_SEPARATOR === '/' ? 'Z:' : '') . strtr(dirname(__DIR__), '/', '\\') . '\\src' => '../src',
    ],
    'groups' => [
        [
            // drive_msg and grading are one unit. NAOMI's penalties
            // (NAOMI_CHANGE_ARCADE_PENALTIES), lost-points tally, free first segment,
            // late drain and blink, bump cooldown, no blocking penalties, announce rule,
            // run-passed sprite, banner attribute, arcade run end screen and reline
            // change most functions; the late-blink and reline functions are new.
            // onFadeRunFailed is not in NAOMI's object (static and unreferenced).
            "tests" => [
                "../tests/02b2f0_grading/8c02b2f0_drawMsgGlyphRow.php",
                "tests/02b2f0_grading/8c02b388_driveMsgDraw.php",
                "tests/02b2f0_grading/8c02b464_adjustPoints.php",
                "../tests/02b2f0_grading/8c02b578_armCooldowns.php",
                "tests/02b2f0_grading/8c02b5d0_knockBackPlayer.php",
                "tests/02b2f0_grading/8c02b6d4_handleBump.php",
                "tests/02b2f0_grading/8c02b7ea_gradeWallHit.php",
                "tests/02b2f0_grading/8c02b864_gradeOffCourseSevere.php",
                "tests/02b2f0_grading/8c02b886_gradeOffCourse.php",
                "tests/02b2f0_grading/8c02b8b8_gradeSignals.php",
                "tests/02b2f0_grading/8c02b986_gradeLaneUse.php",
                "tests/02b2f0_grading/8c02bb1c_gradeIntersection.php",
                "tests/02b2f0_grading/8c02bcd8_gradeFrame.php",
                "tests/02b2f0_grading/8c02c072_runPhaseTask.php",
                "tests/02b2f0_grading/8c02c46a_GradeInstall.php",
                "../tests/02b2f0_grading/8c02c586_GradeRunComplete.php",
                "tests/02b2f0_grading/8c02c624_onFadeStopEnded.php",
                "tests/02b2f0_grading/8c02c69a_driveEndFadeTask.php",
                "../tests/02b2f0_grading/8c02c738_enterDriveEnd.php",
                "../tests/02b2f0_grading/8c02c784_GradeOnFadePracticeEnd.php",
                "tests/02b2f0_grading/8c042c86_resetLateBlink.php",
                "tests/02b2f0_grading/8c042c94_GradeDrawLateBlink.php",
                "tests/02b2f0_grading/8c042cf4_setLateBlink.php",
                "tests/02b2f0_grading/8c042cfc_isLateBlinkOn.php",
                "tests/02b2f0_grading/8c042d02_clearLateBlink.php",
                "tests/02b2f0_grading/8c044042_GradeRestoreReline.php",
                "tests/02b2f0_grading/8c044058_saveReline.php",
                "tests/02b2f0_grading/8c044114_onFadeReline.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/0429c0_grading.obj",
                "../build/output_test_naomi/src/02b2f0_grading.obj",
            ]
        ],
        [
            // No pause (NAOMI_CHANGE_NO_PAUSE); the attract guide, relining and the HUD
            // overlay change GameEnterDrive; GameInit, GameMain and bootTask run NAOMI's
            // I/O, credits, motor, title and boot assets. Every DC test of game is
            // changed: pauseUpdate and attractDemoTask are gone, the rest have NAOMI
            // counterparts.
            "tests" => [
                "tests/0129cc_game/8c012cbc_pauseTask.php",
                "tests/0129cc_game/8c012d06_pauseToggleTask.php",
                "tests/0129cc_game/8c012f9c_runStartViewTask.php",
                "tests/0129cc_game/8c01306e_GameEnterDrive.php",
                "tests/0129cc_game/8c013310_GameStartCourse.php",
                "tests/0129cc_game/8c013388_bootTask.php",
                "tests/0129cc_game/8c0134ec_GameInit.php",
                "tests/0129cc_game/8c01392e_GameMain.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/024eec_game.obj",
                "../build/output_test_naomi/src/core/0129cc_game.obj",
            ]
        ],
        [
            // Every candidate waits (NAOMI_CHANGE_ALL_STOP_CANDIDATES_WAIT); StopSetup
            // has no event stops (NAOMI_CHANGE_NO_EVENT_STOPS) and takes the run clock
            // from the schedule (NAOMI_CHANGE_STOP_SETUP_SCHEDULE); the arrival radius is
            // 5 (NAOMI_CHANGE_STOP_ARRIVAL_RADIUS_5); StopGetRelineArea
            // (NAOMI_CHANGE_RELINE_BUS) and FUN_8c044618
            // (NAOMI_CHANGE_UNUSED_STOP_ADVANCE_ATAN2F) are new.
            "tests" => [
                "../tests/02c884_stop/8c02c884_resetStopState.php",
                "tests/02c884_stop/8c02c8ae_pickWaitingPassengers.php",
                "../tests/02c884_stop/8c02ca96_StopUninstallGroup.php",
                "tests/02c884_stop/8c02caba_StopSetup.php",
                "../tests/02c884_stop/8c02ccae_advanceStopSegment.php",
                "../tests/02c884_stop/8c02ccc6_StopAdvance.php",
                "../tests/02c884_stop/8c02cd6a_StopGetSegment.php",
                "../tests/02c884_stop/8c02cd7a_StopGetArea.php",
                "../tests/02c884_stop/8c02cd92_StopDrawMarker.php",
                "../tests/02c884_stop/8c02ce48_StopUpdateArrival.php",
                "tests/02c884_stop/8c02ce48_StopUpdateArrival.php",
                "tests/02c884_stop/8c044618_FUN_8c044618.php",
                "tests/02c884_stop/8c0446de_StopGetRelineArea.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/044174_stop.obj",
                "../build/output_test_naomi/src/02c884_stop.obj",
            ]
        ],
        [
            // The arcade loading screen and its hold (NAOMI_CHANGE_ARCADE_LOADING_SCREEN)
            // change the load tasks and installs; no interior texture cache
            // (NAOMI_CHANGE_NO_INTERIOR_TEXTURE_CACHE); the refund is a setting
            // (NAOMI_CHANGE_SEGMENT_REFUND_SETTING); the demo requests the guide's
            // assets (NAOMI_CHANGE_ATTRACT_GUIDE).
            "tests" => [
                "tests/013ae8_route/8c013ae8_requestVehicleAssets.php",
                "tests/013ae8_route/8c013b5a_RouteFreeVehicleAssets.php",
                "../tests/013ae8_route/8c013bbc_RouteClearModelSlots.php",
                "../tests/013ae8_route/8c013c34_syncRouteModelAssets.php",
                "../tests/013ae8_route/8c013d42_finishAssetLoad.php",
                "../tests/013ae8_route/8c013d78_RouteStartModelLoadPass.php",
                "../tests/013ae8_route/8c013dae_RouteFreeAllModels.php",
                "../tests/013ae8_route/8c013df6_syncPedestrianAssets.php",
                "../tests/013ae8_route/8c013ee4_RouteFreePedestrianAssets.php",
                "../tests/013ae8_route/8c013f22_freeSegmentAssets.php",
                "../tests/013ae8_route/8c013f78_syncSegmentAssets.php",
                "tests/013ae8_route/8c014088_requestCourseAssets.php",
                "../tests/013ae8_route/8c014322_RouteClearLatch.php",
                "../tests/013ae8_route/8c01432a_RouteGetLatch.php",
                "../tests/013ae8_route/8c014330_RouteSetLatch.php",
                "tests/013ae8_route/8c014338_routeLoadTask.php",
                "tests/013ae8_route/8c0144fc_RouteInstallLoad.php",
                "tests/013ae8_route/8c014550_segmentReloadTask.php",
                "tests/013ae8_route/8c01468e_RouteInstallSegmentReload.php",
                "tests/013ae8_route/8c014784_unusedLoadTask.php",
                "tests/013ae8_route/8c026a3c_RouteFreeQuadSheet.php",
                "tests/013ae8_route/8c026a7a_RouteRequestQuadSheet.php",
                "tests/013ae8_route/8c026b54_RouteRequestLoadingScreen.php",
                "tests/013ae8_route/8c026b98_loadingHoldDone.php",
                "tests/013ae8_route/8c026baa_drawLoadingTimer.php",
                "tests/013ae8_route/8c026c34_drawLoadingDots.php",
                "tests/013ae8_route/8c026cf8_drawLoadingDemo.php",
                "tests/013ae8_route/8c026d62_drawLoadingRoute.php",
                "tests/013ae8_route/8c026dc0_endLoadingScreen.php",
                "tests/013ae8_route/8c026dca_startLoadingScreen.php",
                "tests/013ae8_route/8c026e2c_drawLoadingScreen.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/025bb4_route.obj",
                "../build/output_test_naomi/src/core/013ae8_route.obj",
            ]
        ],
        [
            // demoLoadTask frees the queues and AttractStart sizes them for the
            // overlay (NAOMI_CHANGE_DEMO_QUEUES); two demos from NAOMI's table
            // (NAOMI_CHANGE_ATTRACT_DEMOS); the overlay task and its phases
            // (NAOMI_CHANGE_ATTRACT_GUIDE).
            "tests" => [
                "tests/01594c_attract/8c01594c_demoLoadTask.php",
                "tests/01594c_attract/8c0159ac_AttractStart.php",
                "tests/01594c_attract/8c0280f8_FUN_8c0280f8.php",
                "tests/01594c_attract/8c02817c_AttractRequestAssets.php",
                "tests/01594c_attract/8c0281ba_AttractClearBusCamera.php",
                "tests/01594c_attract/8c0281c2_startExit.php",
                "tests/01594c_attract/8c0281de_tourWaitPhase.php",
                "tests/01594c_attract/8c028260_tourFadePhase.php",
                "tests/01594c_attract/8c0282b0_tourMode.php",
                "tests/01594c_attract/8c0282d6_nextPhase.php",
                "tests/01594c_attract/8c0282ea_guidePhase0.php",
                "tests/01594c_attract/8c028344_guidePhase1.php",
                "tests/01594c_attract/8c028378_guidePhase2.php",
                "tests/01594c_attract/8c028452_guidePhase3.php",
                "tests/01594c_attract/8c0284a6_guidePhase4.php",
                "tests/01594c_attract/8c028558_guidePhase5.php",
                "tests/01594c_attract/8c028608_guidePhase6.php",
                "tests/01594c_attract/8c0286f8_guidePhase7.php",
                "tests/01594c_attract/8c0287e2_guidePhase8.php",
                "tests/01594c_attract/8c0288f0_guidePhase9.php",
                "tests/01594c_attract/8c028940_guidePhase10.php",
                "tests/01594c_attract/8c02897e_guidePhase11.php",
                "tests/01594c_attract/8c0289ac_guideMode.php",
                "tests/01594c_attract/8c028b30_guideTask.php",
                "tests/01594c_attract/8c028bd0_AttractInstallGuide.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/027ff0_attract.obj",
                "../build/output_test_naomi/src/ui/01594c_attract.obj",
            ]
        ],
        [
            // stopSceneTask has no clock catch-up (NAOMI_CHANGE_NO_STOP_CLOCK_CATCH_UP)
            // and other BGM tracks (NAOMI_CHANGE_STOP_BGM_ADX); skipStopTask plays
            // the BGM (NAOMI_CHANGE_SKIP_STOP_PLAYS_BGM); relining skips the
            // stop scene (NAOMI_CHANGE_RELINE_BUS).
            "tests" => [
                "../tests/02d19c_passenger/8c02d19c_drawPassengerSprite.php",
                "../tests/02d19c_passenger/8c02d1f4_drawInterior.php",
                "../tests/02d19c_passenger/8c02d5ca_seatedTask.php",
                "../tests/02d19c_passenger/8c02d21c_boardTask.php",
                "../tests/02d19c_passenger/8c02d46c_exitTask.php",
                "tests/02d19c_passenger/8c02d644_stopSceneTask.php",
                "tests/02d19c_passenger/8c02d8f0_skipStopTask.php",
                "tests/02d19c_passenger/8c02d968_PassengerStopSceneInit.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/044b30_passenger.obj",
                "../build/output_test_naomi/src/02d19c_passenger.obj",
            ]
        ],
        [
            // The relinePoint store (NAOMI_CHANGE_RELINE_BUS), the start cards
            // (NAOMI_CHANGE_SEGMENT_START_CARDS) and the overlay
            // (NAOMI_CHANGE_HUD_OVERLAY) are NAOMI's; updateTask calls into the
            // overlay. The panel edge (NAOMI_FIX_HUD_PANEL_SCREEN_EDGE) is data.
            "tests" => [
                "../tests/01fa78_hud/8c01fa78_showMark.php",
                "../tests/01fa78_hud/8c01fa80_drawTimeDigits.php",
                "../tests/01fa78_hud/8c01fbac_drawHud.php",
                "tests/01fa78_hud/8c01ff48_updateTask.php",
                "tests/01fa78_hud/8c02018c_HudInstall.php",
                "tests/01fa78_hud/8c036578_FUN_8c036578.php",
                "tests/01fa78_hud/8c0365e4_FUN_8c0365e4.php",
                "tests/01fa78_hud/8c036648_FUN_8c036648.php",
                "tests/01fa78_hud/8c0366f4_FUN_8c0366f4.php",
                "tests/01fa78_hud/8c03676c_drawOverlaySprite.php",
                "tests/01fa78_hud/8c03681e_drawOverlayBackdrop.php",
                "tests/01fa78_hud/8c03684c_blinkLamp.php",
                "tests/01fa78_hud/8c03688a_phaseDoors.php",
                "tests/01fa78_hud/8c036950_phaseAnnounce.php",
                "tests/01fa78_hud/8c0369a4_phaseLane.php",
                "tests/01fa78_hud/8c036a2e_phaseSprite5.php",
                "tests/01fa78_hud/8c036a4e_phaseSprite9.php",
                "tests/01fa78_hud/8c036a6e_phaseSprite7.php",
                "tests/01fa78_hud/8c036a8e_phaseSprite8.php",
                "tests/01fa78_hud/8c036aae_phaseSprite10.php",
                "tests/01fa78_hud/8c036ace_setPhaseFromCue.php",
                "tests/01fa78_hud/8c036aee_setMarkArrowFrames.php",
                "tests/01fa78_hud/8c036b08_drainLatePoints.php",
                "tests/01fa78_hud/8c036b54_drawArrows.php",
                "tests/01fa78_hud/8c036c54_drawOnTime.php",
                "tests/01fa78_hud/8c036cb2_overlayTask.php",
                "tests/01fa78_hud/8c036d0e_HudInstallOverlay.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/035dac_hud.obj",
                "../build/output_test_naomi/src/ui/01fa78_hud.obj",
            ]
        ],
        [
            // The cabinet's gear lever and its copies of the pedal functions
            // (NAOMI_CHANGE_ARCADE_BUS_CONTROLS); BusInputUpdate starts game's
            // vibration pattern (NAOMI_CHANGE_CABINET_VIB_PLAYER).
            "tests" => [
                "../tests/024280_bus_input/8c024280_BusInputCapMirrorTraffic.php",
                "tests/024280_bus_input/8c0242ce_updateGearSelector.php",
                "../tests/024280_bus_input/8c024320_applyThrottle.php",
                "../tests/024280_bus_input/8c024530_applyBraking.php",
                "../tests/024280_bus_input/8c024606_applyBrakingSfx.php",
                "tests/024280_bus_input/8c0246b2_BusInputUpdate.php",
                "tests/024280_bus_input/8c03b816_applyThrottleCabinet.php",
                "tests/024280_bus_input/8c03ba24_applyBrakingCabinet.php",
                "tests/024280_bus_input/8c03bafc_applyBrakingSfxCabinet.php",
                "tests/024280_bus_input/8c03bbaa_BusInputUpdateCabinet.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/03aef8_bus_input.obj",
                "../build/output_test_naomi/src/024280_bus_input.obj",
            ]
        ],
        [
            // The driver and tone bank (NAOMI_CHANGE_SOUND_LOADS_OWN_FILES), the
            // partitions (NAOMI_CHANGE_VOICE_AFS_ONLY), the SFX volume steps
            // (NAOMI_CHANGE_MIDI_VOL_STEPS) and the sound mode stubs
            // (NAOMI_CHANGE_NO_SOUND_MODE_CONFIG) are NAOMI's.
            "tests" => [
                "../tests/0100bc_sound/8c0100bc_initEngineVol.php",
                "../tests/0100bc_sound/8c010128_updateEngineVol.php",
                "../tests/0100bc_sound/8c0102d8_updateEngineVoices.php",
                "tests/0100bc_sound/8c01057a_loadAdxPartitions.php",
                "tests/0100bc_sound/8c01065e_initSoundDriver.php",
                "tests/0100bc_sound/8c0108c0_SndSetSoundMode.php",
                "tests/0100bc_sound/8c010924_SndGetSoundMode.php",
                "../tests/0100bc_sound/8c010972_SndSetAdxVol.php",
                "tests/0100bc_sound/8c0109f4_SndSetMidiVol.php",
                "../tests/0100bc_sound/8c010a40_SndUpdateAdxVolFade.php",
                "../tests/0100bc_sound/8c010bae_SndStartAdxFadeOut.php",
                "../tests/0100bc_sound/8c010c2c_unusedStartAdxFadeIn.php",
                "../tests/0100bc_sound/8c010cd6_SndPlayAdx.php",
                "tests/0100bc_sound/8c010e18_SndInit.php",
                "tests/0100bc_sound/8c0215d2_loadSoundFile.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/0211b8_sound.obj",
                "../build/output_test_naomi/src/core/0100bc_sound.obj",
            ]
        ],
        [
            // The cabinet's I/O is NAOMI_CHANGE_CABINET_IO. NAOMI_CHANGE_NO_PAD_VIB_PORT
            // and NAOMI_CHANGE_INPUT_RAW_TASK give three of these NAOMI
            // counterparts; the motor checks are NAOMI_CHANGE_MOTOR_STATUS.
            "tests" => [
                "../tests/012324_io/8c012324_inputMenuTask.php",
                "tests/012324_io/8c012504_inputManualTask.php",
                "tests/012324_io/8c012718_inputAutoTask.php",
                "tests/012324_io/8c023956_inputRawTask.php",
                "tests/012324_io/8c0128cc_IoInstall.php",
                "../tests/012324_io/8c012970_IoPollDrive.php",
                "../tests/012324_io/8c012984_IoCheckColdBoot.php",
                "tests/012324_io/8c023a4e_FUN.php",
                "tests/012324_io/8c023ab8_FUN.php",
                "tests/012324_io/8c023b74_FUN.php",
                "tests/012324_io/8c023b84_FUN.php",
                "tests/012324_io/8c023be8_motorPhaseStart.php",
                "tests/012324_io/8c023c26_motorPhaseSync.php",
                "tests/012324_io/8c023c5e_motorPhaseAwaitReset.php",
                "tests/012324_io/8c023c88_motorPhaseReset.php",
                "tests/012324_io/8c023ca0_motorHandshake.php",
                "tests/012324_io/8c023d34_IoMotorUpdate.php",
                "tests/012324_io/8c023d42_motorLinkReset.php",
                "tests/012324_io/8c023d52_IoCheckLink.php",
                "tests/012324_io/8c023d9c_showIoError.php",
                "tests/012324_io/8c023f1a_checkBoard.php",
                "tests/012324_io/8c023f7e_IoReleaseTexture.php",
                "tests/012324_io/8c023fd4_IoLoadTexture.php",
                "tests/012324_io/8c024012_IoLoadMacFiles.php",
                "tests/012324_io/8c0240a0_IoQueueMacFile.php",
                "tests/012324_io/8c0240c8_IoClearMacFiles.php",
                "tests/012324_io/8c024110_idShowStep.php",
                "tests/012324_io/8c02416c_idCodeStep.php",
                "tests/012324_io/8c024258_idCheckTask.php",
                "tests/012324_io/8c02426a_IoInstallIdCheck.php",
                "tests/012324_io/8c024294_IoApplyVolume.php",
                "tests/012324_io/8c0242f4_IoVibStart.php",
                "tests/012324_io/8c024332_IoVibStep.php",
                "tests/012324_io/8c0243a2_IoVibReset.php",
                "tests/012324_io/8c0243e0_motorSetupStep.php",
                "tests/012324_io/8c0244f4_motorSetupTask.php",
                "tests/012324_io/8c024514_IoInstallMotorSetup.php",
                "tests/012324_io/8c024554_IoMotorSend.php",
                "tests/012324_io/8c024560_IoSetLamps.php",
                "tests/012324_io/8c0245a0_IoSendOutputs.php",
                "tests/012324_io/8c0246b0_resetOutputs.php",
                "tests/012324_io/8c0246c2_IoSetRankName.php",
                "tests/012324_io/8c0246ea_IoSubtractTally.php",
                "tests/012324_io/8c0246f4_compareStage.php",
                "tests/012324_io/8c024714_compareScore.php",
                "tests/012324_io/8c024758_compareTime.php",
                "tests/012324_io/8c02476e_IoRankInsert.php",
                "tests/012324_io/8c0248d8_IoRecordPlay.php",
                "tests/012324_io/8c024976_IoStartPlay.php",
                "tests/012324_io/8c024996_IoMarkWarningShown.php",
                "tests/012324_io/8c0249a0_IoShouldShowWarning.php",
                "tests/012324_io/8c0249ac_IoGetLateDrain.php",
                "tests/012324_io/8c0249b2_IoGetMotorType.php",
                "tests/012324_io/8c0249b8_IoGetSegmentRefund.php",
                "tests/012324_io/8c0249be_IoGetOperatorSettings.php",
                "tests/012324_io/8c0249d0_IoGetRanking.php",
                "tests/012324_io/8c0249e4_IoGetAxisRange.php",
                "tests/012324_io/8c024a68_defaultSettings.php",
                "tests/012324_io/8c024aee_loadSettings.php",
                "tests/012324_io/8c024b44_coinInserted.php",
                "tests/012324_io/8c024ba0_IoUpdateCredits.php",
                "tests/012324_io/8c024c14_IoGetSteering.php",
                "tests/012324_io/8c024c26_IoGetAxis.php",
                "tests/012324_io/8c024c7e_IoGetSwitches.php",
                "tests/012324_io/8c024ce6_readReplies.php",
                "tests/012324_io/8c024dd4_IoReadSwitches.php",
                "tests/012324_io/8c024e4c_IoStart.php",
                "tests/012324_io/8c024e8e_IoInit.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/023468_io.obj",
                "../build/output_test_naomi/src/core/012324_io.obj",
            ]
        ],
        [
            // installResults no longer requests the common resources
            // (NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT); the run-end screen is
            // NAOMI_CHANGE_ARCADE_RUN_END_SCREEN.
            "tests" => [
                "../tests/01d7fc_results/8c01d7fc_drawScoreDigits.php",
                "../tests/01d7fc_results/8c01d864_drawPrompt.php",
                "../tests/01d7fc_results/8c01d8e0_resultsTask.php",
                "tests/01d7fc_results/8c01df8e_installResults.php",
                "../tests/01d7fc_results/8c01e0b4_ResultsShowPassedRun.php",
                "../tests/01d7fc_results/8c01e24e_ResultsShowFailedRun.php",
                "tests/01d7fc_results/8c0344ba_runEndScreenExit.php",
                "tests/01d7fc_results/8c0344f2_runEndScreenHold.php",
                "tests/01d7fc_results/8c034524_runEndScreenTask.php",
                "tests/01d7fc_results/8c034580_ResultsShowRunEndScreen.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/033a6c_results.obj",
                "../build/output_test_naomi/src/ui/01d7fc_results.obj",
            ]
        ],
        [
            // The slots grow a start-phase byte (NAOMI_CHANGE_SCENE_OBJECT_START_PHASE),
            // so the tests of the three functions that index or fill them have
            // NAOMI counterparts.
            "tests" => [
                "../tests/029acc_scene_objects/8c029acc_SceneObjectsClearAssetRequestTable.php",
                "tests/029acc_scene_objects/8c029ad4_SceneObjectsStartAssetRequests.php",
                "tests/029acc_scene_objects/8c029cfe_SceneObjectsFreeAssetRequests.php",
                "../tests/029acc_scene_objects/8c029e46_drawFlyByModel.php",
                "../tests/029acc_scene_objects/8c029e68_flyByModelTask.php",
                "../tests/029acc_scene_objects/8c029e94_rowFlyByTask.php",
                "../tests/029acc_scene_objects/8c029f2a_drawDatModel.php",
                "../tests/029acc_scene_objects/8c029f42_initDatBlob.php",
                "../tests/029acc_scene_objects/8c029f54_advanceDatBlob.php",
                "../tests/029acc_scene_objects/8c029fcc_rowDatTask.php",
                "../tests/029acc_scene_objects/8c02a048_drawRowModel.php",
                "../tests/029acc_scene_objects/8c02a08a_rowModelTask.php",
                "../tests/029acc_scene_objects/8c02a0d6_drawRowMotionModel.php",
                "../tests/029acc_scene_objects/8c02a120_rowMotionModelTask.php",
                "../tests/029acc_scene_objects/8c02a1b2_drawRowSimpleModel.php",
                "../tests/029acc_scene_objects/8c02a1f0_rowSimpleModelTask.php",
                "../tests/029acc_scene_objects/8c02a206_drawRowMaterialModel.php",
                "../tests/029acc_scene_objects/8c02a27c_rowMaterialModelTask.php",
                "../tests/029acc_scene_objects/8c02a322_resolveObjectGrandchildren.php",
                "../tests/029acc_scene_objects/8c02a370_setGrandchildEvalFlags.php",
                "../tests/029acc_scene_objects/8c02a47c_drawFumiCrossing.php",
                "../tests/029acc_scene_objects/8c02a4f8_fumiCrossingTask.php",
                "../tests/029acc_scene_objects/8c02a5d0_setSimpleLightCallback.php",
                "../tests/029acc_scene_objects/8c02a60e_execRowTaskGroupTask.php",
                "tests/029acc_scene_objects/8c02a6ac_SceneObjectsInstall.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/0410b8_scene_objects.obj",
                "../build/output_test_naomi/src/029acc_scene_objects.obj",
            ]
        ],
        [
            // The DC test's boarding path still holds; NAOMI's covers
            // NAOMI_CHANGE_ARCADE_BUS_CONTROLS and NAOMI_CHANGE_DEMO_BUS_CAMERA.
            "tests" => [
                "../tests/022bdc_bus/8c022bdc_BusTask.php",
                "tests/022bdc_bus/8c022bdc_BusTask.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/0397b8_bus.obj",
                "../build/output_test_naomi/src/022bdc_bus.obj",
            ]
        ],
        [
            // The draw functions are gone (NAOMI_CHANGE_VM_SCREENS_DRAW_NOTHING),
            // so are their tests; the default view is the cockpit
            // (NAOMI_CHANGE_DEFAULT_VIEW_COCKPIT); NAOMI has Rev A's save-days
            // clamp, which the DC test of FileSelectIsSaveValid predates.
            "tests" => [
                "../tests/018644_file_select/8c018644_loadFileTask.php",
                "../tests/018644_file_select/8c018784_startVmLoad.php",
                "../tests/018644_file_select/8c0187d0_FileSelectFreeBuffers.php",
                "tests/018644_file_select/8c018804_FileSelectIsSaveValid.php",
                "tests/018644_file_select/8c018862_FileSelectResetSettingDefaults.php",
                "../tests/018644_file_select/8c0188bc_FileSelectResetKeyConfigDefaults.php",
                "../tests/018644_file_select/8c0188dc_FileSelectResetSoundDefaults.php",
                "../tests/018644_file_select/8c01890a_FileSelectResetProgress.php",
                "../tests/018644_file_select/8c01895e_FileSelectResetNewGame.php",
                "../tests/018644_file_select/8c0189d2_FileSelectResetOptionDefaults.php",
                "../tests/018644_file_select/8c0189fc_FileSelectApplySoundSettings.php",
                "../tests/018644_file_select/8c018a22_buildFileList.php",
                "tests/018644_file_select/8c018e7e_fileSelectTask.php",
                "../tests/018644_file_select/8c019334_FileSelectEnter.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/031410_file_select.obj",
                "../build/output_test_naomi/src/ui/018644_file_select.obj",
            ]
        ],
        [
            // The draw functions draw nothing
            // (NAOMI_CHANGE_VM_SCREENS_DRAW_NOTHING); vmMenuTask writes
            // bupInfo at 0x7c (NAOMI_CHANGE_MENU_STATE_WORD_0X78) and does not
            // enter file select (NAOMI_CHANGE_VM_SELECT_SKIPS_FILE_SELECT).
            "tests" => [
                "../tests/0193c8_vm_select/8c0193c8_mountWaitTask.php",
                "../tests/0193c8_vm_select/8c01940e_VmSelectMountAll.php",
                "../tests/0193c8_vm_select/8c01946a_unmountTask.php",
                "../tests/0193c8_vm_select/8c0194de_VmSelectUnmountAll.php",
                "../tests/0193c8_vm_select/8c019504_VmSelectFreeAndClear.php",
                "../tests/0193c8_vm_select/8c019550_VmSelectUpdateAllStatus.php",
                "../tests/0193c8_vm_select/8c01967c_VmSelectUpdateStatus.php",
                "../tests/0193c8_vm_select/8c019730_saveFileExists.php",
                "../tests/0193c8_vm_select/8c019788_initCursorLerp.php",
                "tests/0193c8_vm_select/8c0197c0_drawVmMenu.php",
                "tests/0193c8_vm_select/8c019852_drawVmWarning.php",
                "tests/0193c8_vm_select/8c0198a0_vmMenuTask.php",
                "../tests/0193c8_vm_select/8c019e44_VmSelectEnter.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/031db0_vm_select.obj",
                "../build/output_test_naomi/src/ui/0193c8_vm_select.obj",
            ]
        ],
        [
            // The texlist and PVM loaders' NAOMI counterparts cover
            // NAOMI_CHANGE_CHECKSUM_FAIL_CORRUPTS_LOADS.
            "tests" => [
                "../tests/011120_asset_queues/8c011124_initDatQueue.php",
                "../tests/011120_asset_queues/8c011120_AsqNop.php",
                "../tests/011120_asset_queues/8c01116a_resetDatQueue.php",
                "../tests/011120_asset_queues/8c0111b4_taskLoadQueuedDats.php",
                "../tests/011120_asset_queues/8c011310_sortAndLoadDatQueue.php",
                "../tests/011120_asset_queues/8c0114cc_taskLoadQueuedNjs.php",
                "../tests/011120_asset_queues/8c0116b6_sortAndLoadNjQueue.php",
                "../tests/011120_asset_queues/8c0117a4_freeNjQueue.php",
                "../tests/011120_asset_queues/8c0117b8_initTexlistQueue.php",
                "../tests/011120_asset_queues/8c0117fe_resetTexlistQueue.php",
                "../tests/011120_asset_queues/8c01181c_AsqRequestTexlist.php",
                "tests/011120_asset_queues/8c01183e_taskLoadQueuedTexlists.php",
                "../tests/011120_asset_queues/8c0119f8_loadTexlistQueue.php",
                "../tests/011120_asset_queues/8c011a42_texlistQueueIsIdle.php",
                "../tests/011120_asset_queues/8c011a48_freeTexlistQueue.php",
                "../tests/011120_asset_queues/8c011a5c_initPvmQueue.php",
                "../tests/011120_asset_queues/8c011aa8_resetPvmQueue.php",
                "../tests/011120_asset_queues/8c011ac0_AsqRequestPvm.php",
                "tests/011120_asset_queues/8c011b00_taskLoadQueuedPvms.php",
                "../tests/011120_asset_queues/8c011d24_sortAndLoadPvmQueue.php",
                "../tests/011120_asset_queues/8c011e22_pvmQueueIsIdle.php",
                "../tests/011120_asset_queues/8c011e28_freePvmQueue.php",
                "../tests/011120_asset_queues/8c011e3c_AsqReleaseAndFreeTexlist.php",
                "../tests/011120_asset_queues/8c011e60_asqFreeTexlist.php",
                "../tests/011120_asset_queues/8c011e80_taskProcessQueues.php",
                "../tests/011120_asset_queues/8c011f36_AsqInitQueues.php",
                "../tests/011120_asset_queues/8c011f6c_AsqResetQueues.php",
                "../tests/011120_asset_queues/8c011f7e_AsqFreeQueues.php",
                "../tests/011120_asset_queues/8c011fe0_AsqProcessQueues.php",
                "../tests/011120_asset_queues/8c012030_AsqRequestModels.php",
                "../tests/011120_asset_queues/8c0120fe_AsqFreeModels.php",
                "../tests/011120_asset_queues/8c012160_AsqSetSeedA.php",
                "../tests/011120_asset_queues/8c012166_AsqGetRandomA.php",
                "../tests/011120_asset_queues/8c012178_AsqGetRandomInRangeA.php",
                "../tests/011120_asset_queues/8c0121a2_AsqSetSeedB.php",
                "../tests/011120_asset_queues/8c0121a8_AsqGetRandomB.php",
                "../tests/011120_asset_queues/8c0121be_AsqGetRandomInRangeB.php",
                "../tests/011120_asset_queues/8c0121e8_AsqApplyButtonConfig.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/02219c_asset_queues.obj",
                "../build/output_test_naomi/src/core/011120_asset_queues.obj",
            ]
        ],
        [
            // BusCameraUpdate's test presses the pad's Y
            // (NAOMI_CHANGE_ARCADE_VIEW_BUTTON) and expects the cockpit camera
            // at the bus's position (NAOMI_CHANGE_COCKPIT_CAMERA_IN_BUS_FRAME).
            "tests" => [
                "../tests/024b4c_bus_camera/8c024b4c_BusCameraSaveState.php",
                "../tests/024b4c_bus_camera/8c024b86_BusCameraRestoreState.php",
                "../tests/024b4c_bus_camera/8c024bb8_BusCameraDrawBusModel.php",
                "../tests/024b4c_bus_camera/8c024d6c_positionCamera.php",
                "../tests/024b4c_bus_camera/8c024f32_BusCameraApplyMode.php",
                "tests/024b4c_bus_camera/8c025078_BusCameraUpdate.php",
                "../tests/024b4c_bus_camera/8c025604_BusCameraUpdateMirror.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/03c0a4_bus_camera.obj",
                "../build/output_test_naomi/src/024b4c_bus_camera.obj",
            ]
        ],
        [
            // NAOMI changes what both DC tests check: vibration
            // (NAOMI_CHANGE_CABINET_VIB_PLAYER), the stop-name ADX
            // (NAOMI_CHANGE_STOP_NAME_ADX) and DriveCueInit's reverse-beep
            // reset (NAOMI_CHANGE_REVERSE_BEEP).
            "tests" => [
                "tests/020214_drive_cue/8c020214_driveCueTask.php",
                "tests/020214_drive_cue/8c020528_DriveCueInit.php",
                "tests/020214_drive_cue/8c0370c8_DriveCueStopReverseBeep.php",
                "tests/020214_drive_cue/8c0370e4_DriveCueStartReverseBeep.php",
                "tests/020214_drive_cue/8c0370f8_clearReverseBeep.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/036dc0_drive_cue.obj",
                "../build/output_test_naomi/src/020214_drive_cue.obj",
            ]
        ],
        [
            // initEntryState's segment-advance test leaves the next opcode
            // unset (NAOMI_FIX_TRAFFIC_SPAWN_PAST_PATH_END), and
            // TrafficRunEntryScript's opcode-1 test var_tampered_8c173ca8
            // (NAOMI_CHANGE_TRAFFIC_SPEED_OVERRIDE).
            "tests" => [
                "../tests/026710_traffic/8c026710_TrafficResolvePathBlocks.php",
                "tests/026710_traffic/8c026748_initEntryState.php",
                "../tests/026710_traffic/8c026bc4_TrafficUpdateHeading.php",
                "../tests/026710_traffic/8c026ca2_TrafficAdvanceOnPath.php",
                "../tests/026710_traffic/8c026da4_TrafficRelocatePlacementTable.php",
                "../tests/026710_traffic/8c026dcc_TrafficMarkSignalIdsInUse.php",
                "../tests/026710_traffic/8c026eaa_TrafficComputeBlockedSpeed.php",
                "../tests/026710_traffic/8c026f7e_TrafficBlinkTurnSignal.php",
                "../tests/026710_traffic/8c026fb0_TrafficRemainingPathDistance.php",
                "../tests/026710_traffic/8c026fcc_TrafficSeekPathRecord.php",
                "tests/026710_traffic/8c027012_TrafficRunEntryScript.php",
                "../tests/026710_traffic/8c0272b8_spawnEntry.php",
                "../tests/026710_traffic/8c02756a_applyLighting.php",
                "../tests/026710_traffic/8c0275d4_updateTask.php",
                "../tests/026710_traffic/8c02769e_TrafficInit.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/03dc74_traffic.obj",
                "../build/output_test_naomi/src/026710_traffic.obj",
            ]
        ],
        [
            // AlbumEnter's test expects DC's resourceGroupA_0x00 free
            // (NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT).
            "tests" => [
                "../tests/01d290_album/8c01d290_drawGrid.php",
                "../tests/01d290_album/8c01d300_albumMenuTask.php",
                "tests/01d290_album/8c01d6e2_AlbumEnter.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/02f4c8_album.obj",
                "../build/output_test_naomi/src/ui/01d290_album.obj",
            ]
        ],
        [
            // drawLayer's type 7 test expects a skip (NAOMI_CHANGE_DRAW_CMD_CALL_ALT),
            // fadeOutTask's no var_sceneVisible write (NAOMI_CHANGE_FADE_OUT_HIDES_SCENE).
            "tests" => [
                "../tests/022464_render/8c022464_drawLayer_multi.php",
                "../tests/022464_render/8c022464_drawLayer_type0.php",
                "../tests/022464_render/8c022464_drawLayer_types1to4.php",
                "tests/022464_render/8c022464_drawLayer_types5to7.php",
                "../tests/022464_render/8c022560_RenderDrawFrame_arrival_no_mirror.php",
                "../tests/022464_render/8c022560_RenderDrawFrame_arrival_variants.php",
                "../tests/022464_render/8c022560_RenderDrawFrame_edge_states.php",
                "../tests/022464_render/8c022560_RenderDrawFrame_fade_complete.php",
                "../tests/022464_render/8c022560_RenderDrawFrame_fade_out.php",
                "../tests/022464_render/8c022560_RenderDrawFrame_fade_start.php",
                "../tests/022464_render/8c022560_RenderDrawFrame_idle.php",
                "../tests/022464_render/8c0228a2_RenderStartRunFade_fade_in_start.php",
                "../tests/022464_render/8c022910_RenderDrawFrameMainOnly_edge_states.php",
                "../tests/022464_render/8c022910_RenderDrawFrameMainOnly_fade_complete.php",
                "../tests/022464_render/8c022910_RenderDrawFrameMainOnly_fade_start.php",
                "../tests/022464_render/8c022910_RenderDrawFrameMainOnly_gate_draw.php",
                "../tests/022464_render/8c022910_RenderDrawFrameMainOnly_idle.php",
                "../tests/022464_render/8c022a54_fadeInTask.php",
                "../tests/022464_render/8c022a9c_RenderStartFadeIn.php",
                "tests/022464_render/8c022ad0_fadeOutTask.php",
                "../tests/022464_render/8c022b60_RenderStartFadeOut.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/039030_render.obj",
                "../build/output_test_naomi/src/022464_render.obj",
            ]
        ],
        [
            // CourseMenuReturn's test expects DC's CourseMenuRequestCommonResources
            // call (NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT), and
            // CourseMenuRequestCommonResources' DC's file names
            // (NAOMI_CHANGE_ARCADE_COMMON_RESOURCES).
            "tests" => [
                "../tests/016d2c_course_menu/8c016d2c_CourseMenuInterpolateCursor.php",
                "../tests/016d2c_course_menu/8c016dc6_startCursorMove.php",
                "../tests/016d2c_course_menu/8c016e6c_drawInteger.php",
                "../tests/016d2c_course_menu/8c016ed2_getWeekDayIndex.php",
                "../tests/016d2c_course_menu/8c016ee6_CourseMenuDrawDateAndExp.php",
                "../tests/016d2c_course_menu/8c016f98_instructorDialogTask.php",
                "../tests/016d2c_course_menu/8c0170c6_CourseMenuInstallDialog.php",
                "../tests/016d2c_course_menu/8c017108_swapDialogMessageBox.php",
                "../tests/016d2c_course_menu/8c017126_handleCourseMenuInput.php",
                "../tests/016d2c_course_menu/8c0172dc_CourseMenuBuildCourseUnlockList.php",
                "../tests/016d2c_course_menu/8c0173e6_CourseMenuApplyUnlocks.php",
                "../tests/016d2c_course_menu/8c017420_buildStoryDialogQueue.php",
                "../tests/016d2c_course_menu/8c017590_drawCourseButtons.php",
                "../tests/016d2c_course_menu/8c017718_storyMenuTask.php",
                "../tests/016d2c_course_menu/8c017a20_buildFreeRunDialogQueue.php",
                "../tests/016d2c_course_menu/8c017ada_freeRunMenuTask.php",
                "../tests/016d2c_course_menu/8c017d54_refreshCourseGrid.php",
                "../tests/016d2c_course_menu/8c017e18_CourseMenuEnter.php",
                "tests/016d2c_course_menu/8c017ef2_CourseMenuReturn.php",
                "../tests/016d2c_course_menu/8c01803e_drawFixedInteger.php",
                "../tests/016d2c_course_menu/8c018118_drawRouteInfo.php",
                "../tests/016d2c_course_menu/8c0181b6_courseConfirmMenuTask.php",
                "../tests/016d2c_course_menu/8c0184cc_courseMenuConfirmInit.php",
                "tests/016d2c_course_menu/8c01852c_CourseMenuRequestCommonResources.php",
                "../tests/016d2c_course_menu/8c018568_CourseMenuRequestSysResgrp.php",
                "../tests/016d2c_course_menu/8c0185c4_CourseMenuFreeResourceGroup.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/02fafc_course_menu.obj",
                "../build/output_test_naomi/src/ui/016d2c_course_menu.obj",
            ]
        ],
        [
            "tests" => [
                "../tests/02239c_render_queue/8c02239c_RenderQueueReset.php",
                "../tests/02239c_render_queue/8c0223b2_queueObjectDraw.php",
                "../tests/02239c_render_queue/8c0223ea_RenderQueueDraw.php",
                "../tests/02239c_render_queue/8c022420_RenderQueueDraw2.php",
                "tests/02239c_render_queue/8c038ff0_RenderQueueDrawAlt.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/038f34_render_queue.obj",
                "../build/output_test_naomi/src/02239c_render_queue.obj",
            ]
        ],
        [
            // ProfileFileEnter's test expects DC's resourceGroupA_0x00 free
            // (NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT).
            "tests" => [
                "../tests/01c980_profile_file/8c01c980_ProfileFileUpdateUnlocks.php",
                "../tests/01c980_profile_file/8c01c9f2_drawUnlockGrid.php",
                "../tests/01c980_profile_file/8c01cac8_drawPage.php",
                "../tests/01c980_profile_file/8c01cbec_enterPage.php",
                "../tests/01c980_profile_file/8c01ccec_menuTask.php",
                "tests/01c980_profile_file/8c01d1c4_ProfileFileEnter.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/02ebc0_profile_file.obj",
                "../build/output_test_naomi/src/ui/01c980_profile_file.obj",
            ]
        ],
        [
            // Both DC tests read var_relining_8c1d8d1c's arms
            // (NAOMI_CHANGE_RELINE_BUS), so they have NAOMI counterparts.
            "tests" => [
                "tests/023310_bus_init/8c023310_placeBus.php",
                "tests/023310_bus_init/8c023610_BusInitStart.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/039f4c_bus_init.obj",
                "../build/output_test_naomi/src/023310_bus_init.obj",
            ]
        ],
        [
            "tests" => [
                "../tests/014f54_sprite/8c014f54_SpriteDraw.php",
                "../tests/014f54_sprite/8c014ff6_drawSpriteLerp.php",
                "tests/014f54_sprite/8c027570_SpriteGetQuadSize.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/02749c_sprite.obj",
                "../build/output_test_naomi/src/core/014f54_sprite.obj",
            ]
        ],
        [
            // PracticeMenuReturn's test expects DC's CourseMenuRequestCommonResources
            // call (NAOMI_CHANGE_COMMON_RESOURCES_RESIDENT).
            "tests" => [
                "../tests/01e27c/8c01e27c_lessonDescriptionTask.php",
                "../tests/01e27c/8c01e576_enterDescription.php",
                "../tests/01e27c/8c01e63c_lessonGuideTask.php",
                "../tests/01e27c/8c01e920_enterGuide.php",
                "../tests/01e27c/8c01e992_buildDialogQueue.php",
                "../tests/01e27c/8c01ead8_drawDigits.php",
                "../tests/01e27c/8c01ebc8_scrollTowardSelection.php",
                "../tests/01e27c/8c01ebf2_lessonMenuTask.php",
                "../tests/01e27c/8c01f114_PracticeMenuEnter.php",
                "tests/01e27c_practice_menu/8c01f21c_PracticeMenuReturn.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/0345c4_practice_menu.obj",
                "../build/output_test_naomi/src/ui/01e27c_practice_menu.obj",
            ]
        ],
        [
            "tests" => [
                "../tests/01f3c0_ending/8c01f3c0_selectEndingDialog.php",
                "tests/01f3c0_ending/8c01f954_EndingStart.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/0356fc_ending.obj",
                "../build/output_test_naomi/src/ui/01f3c0_ending.obj",
            ]
        ],
        [
            "tests" => [
                "tests/016108_resgrp_free/8c016108_ResGroupFreeAll.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/02c87c_resgrp_free.obj",
                "../build/output_test_naomi/src/ui/016108_resgrp_free.obj",
            ]
        ],
        [
            "tests" => [
                "../tests/01614c_replay_menu/8c01614c_ReplayMenuUninstallDrive.php",
                "tests/01614c_replay_menu/8c016182_ReplayMenuFreeSessionAssets.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/02c8b4_replay_menu.obj",
                "../build/output_test_naomi/src/ui/01614c_replay_menu.obj",
            ]
        ],
        [
            'tests' => [
                "../tests/02a9fc_message_box/8c02a9fc_relocateMessageText.php",
                "../tests/02a9fc_message_box/8c02aa28_MessageBoxClearAssets.php",
                "../tests/02a9fc_message_box/8c02aa36_MessageBoxRequestAssets.php",
                "../tests/02a9fc_message_box/8c02ab7a_slideshowTask.php",
                "../tests/02a9fc_message_box/8c02ad8c_MessageBoxStart.php",
                "../tests/02a9fc_message_box/8c02adee_MessageBoxFreeAssets.php",
                "../tests/02a9fc_message_box/8c02ae3e_MessageBoxOpenTextbox.php",
                "../tests/02a9fc_message_box/8c02aefc_MessageBoxSetText.php",
                "../tests/02a9fc_message_box/8c02af1c_MessageBoxDrawText.php",
                "../tests/02a9fc_message_box/8c02af32_MessageBoxFreeTextboxes.php",
                "tests/02a9fc_message_box/8c042554_MessageBoxScrollWrapped.php",
                "tests/02a9fc_message_box/8c04255a_MessageBoxScrollStart.php",
                "tests/02a9fc_message_box/8c042592_MessageBoxScroll.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/041ff4_message_box.obj",
                "../build/output_test_naomi/src/02a9fc_message_box.obj",
            ]
        ],
        [
            // CinematicStartTour's test expects DC's two-line textbox
            // (NAOMI_CHANGE_TOUR_TEXTBOX_ONE_LINE).
            "tests" => [
                "../tests/025870_cinematic/8c025870_CinematicBoardingCamera.php",
                "../tests/025870_cinematic/8c0258ba_applyShotPosition.php",
                "../tests/025870_cinematic/8c025906_CinematicUpdateCamera.php",
                "../tests/025870_cinematic/8c0259e8_demoShotTask.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/03cdd4_cinematic.obj",
                "../build/output_test_naomi/src/025870_cinematic.obj",
            ]
        ],
        [
            "tests" => [
                "tests/0275ac_quad_sprite/8c0275ac_QuadSpriteDrawPadded.php",
                "tests/0275ac_quad_sprite/8c027660_QuadSpriteDraw.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/0275ac_quad_sprite.obj",
                "../build/output_test_naomi/naomi/src/0275ac_quad_sprite.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/nl/0474b0_cart/8c0474b0_nlaPFSBAccessBank.php",
                "tests/lib/nl/0474b0_cart/8c0474c4_nlaPFSBDecodeRequest.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/nl/0474b0_cart.obj",
                "../build/output_test_naomi/naomi/src/lib/nl/0474b0_cart.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/nl/0475c4/8c0475c4_FUN.php",
                "tests/lib/nl/0475c4/8c0476f8_FUN.php",
                "tests/lib/nl/0475c4/8c047716_FUN.php",
                "tests/lib/nl/0475c4/8c047750_FUN.php",
                "tests/lib/nl/0475c4/8c047844_FUN.php",
                "tests/lib/nl/0475c4/8c04787e_FUN.php",
                "tests/lib/nl/0475c4/8c047962_FUN.php",
                "tests/lib/nl/0475c4/8c04799c_FUN.php",
                "tests/lib/nl/0475c4/8c047a34_FUN.php",
                "tests/lib/nl/0475c4/8c047a3a_FUN.php",
                "tests/lib/nl/0475c4/8c047b5c_FUN.php",
                "tests/lib/nl/0475c4/8c047b72_FUN.php",
                "tests/lib/nl/0475c4/8c047bb8_FUN.php",
                "tests/lib/nl/0475c4/8c047bde_FUN.php",
                "tests/lib/nl/0475c4/8c047c10_FUN.php",
                "tests/lib/nl/0475c4/8c047ca0_FUN.php",
                "tests/lib/nl/0475c4/8c047caa_FUN.php",
                "tests/lib/nl/0475c4/8c047cbc_FUN.php",
                "tests/lib/nl/0475c4/8c047cee_FUN.php",
                "tests/lib/nl/0475c4/8c047d40_FUN.php",
                "tests/lib/nl/0475c4/8c047d78_FUN.php",
                "tests/lib/nl/0475c4/8c047daa_FUN.php",
                "tests/lib/nl/0475c4/8c047dc0_FUN.php",
                "tests/lib/nl/0475c4/8c047dda_FUN.php",
                "tests/lib/nl/0475c4/8c047dde_FUN.php",
                "tests/lib/nl/0475c4/8c047f74_FUN.php",
                "tests/lib/nl/0475c4/8c047f84_FUN.php",
                "tests/lib/nl/0475c4/8c047f94_nlaInitCreditData.php",
                "tests/lib/nl/0475c4/8c047fa2_nlaCredirServiceModeChange.php",
                "tests/lib/nl/0475c4/8c047fc2_FUN.php",
                "tests/lib/nl/0475c4/8c047fd2_FUN.php",
                "tests/lib/nl/0475c4/8c047fe0_nlaCreditProcess.php",
                "tests/lib/nl/0475c4/8c048000_FUN.php",
                "tests/lib/nl/0475c4/8c04800e_FUN.php",
                "tests/lib/nl/0475c4/8c04801c_nlaGetTestModeCount.php",
                "tests/lib/nl/0475c4/8c048030_nlaSetTestModeCount.php",
                "tests/lib/nl/0475c4/8c048060_nlaJumpGameMode.php",
                "tests/lib/nl/0475c4/8c048076_nlaJumpTestMode.php",
                "tests/lib/nl/0475c4/8c04808c_nlaJumpGameTestMode.php",
                "tests/lib/nl/0475c4/8c0480a2_nlaGetBootFuncitonAddress.php",
                "tests/lib/nl/0475c4/8c0480ac_nlaJumpMultiGame.php",
                "tests/lib/nl/0475c4/8c0480c2_nlaLoadProgramMultiSlave.php",
                "tests/lib/nl/0475c4/8c048230_nlaROMTypeSet.php",
                "tests/lib/nl/0475c4/8c04835e_FUN.php",
                "tests/lib/nl/0475c4/8c048364_FUN.php",
                "tests/lib/nl/0475c4/8c048418_nlaGetROMCRC.php",
                "tests/lib/nl/0475c4/8c048484_FUN.php",
                "tests/lib/nl/0475c4/8c048996_FUN.php",
                "tests/lib/nl/0475c4/8c0489e2_FUN.php",
                "tests/lib/nl/0475c4/8c048a20_FUN.php",
                "tests/lib/nl/0475c4/8c048b1c_FUN.php",
                "tests/lib/nl/0475c4/8c048c2c_nlaVersionInfo.php",
                "tests/lib/nl/0475c4/8c048c32_FUN.php",
                "tests/lib/nl/0475c4/8c048c74_FUN.php",
                "tests/lib/nl/0475c4/8c048cc2_FUN.php",
                "tests/lib/nl/0475c4/8c048d64_FUN.php",
                "tests/lib/nl/0475c4/8c048dbe_FUN.php",
                "tests/lib/nl/0475c4/8c048de6_nlaCreditConfForce.php",
                "tests/lib/nl/0475c4/8c048eb6_nlaSetSystemFlagForce.php",
                "tests/lib/nl/0475c4/8c048f02_nlaGetSystemFlag.php",
                "tests/lib/nl/0475c4/8c048f46_nlaCheckReleaseBootROM.php",
                "tests/lib/nl/0475c4/8c048f4c_nlaGetTotalTime.php",
                "tests/lib/nl/0475c4/8c048f54_FUN.php",
                "tests/lib/nl/0475c4/8c048fb8_nlaJAMMAResetRequest.php",
                "tests/lib/nl/0475c4/8c049032_nlaJAMMARequest.php",
                "tests/lib/nl/0475c4/8c0490c0_nlaJAMMAAcknowledgeRequest.php",
                "tests/lib/nl/0475c4/8c0490f6_nlaJAMMAAcknowledge.php",
                "tests/lib/nl/0475c4/8c049128_nlaJAMMAAcknowledge2.php",
                "tests/lib/nl/0475c4/8c0491e6_nlaJAMMAAcknowledge2Double.php",
                "tests/lib/nl/0475c4/8c0492be_nlaJAMMAAutoCommandEntry.php",
                "tests/lib/nl/0475c4/8c049326_nlaJAMMAAutoCommandHeadRequest.php",
                "tests/lib/nl/0475c4/8c0493ca_nlaOldJAMMAAccess.php",
                "tests/lib/nl/0475c4/8c049460_FUN.php",
                "tests/lib/nl/0475c4/8c0494d6_FUN.php",
                "tests/lib/nl/0475c4/8c04954c_FUN.php",
                "tests/lib/nl/0475c4/8c049568_FUN.php",
                "tests/lib/nl/0475c4/8c0495b8_FUN.php",
                "tests/lib/nl/0475c4/8c0496ea_nlaInitSystemNoBoot.php",
                "tests/lib/nl/0475c4/8c049706_nlaGetBootFlag.php",
                "tests/lib/nl/0475c4/8c049844_nlaInitUserEEPROM.php",
                "tests/lib/nl/0475c4/8c04985c_nlaUpdateUserEEPROM.php",
                "tests/lib/nl/0475c4/8c04986a_nlaUpdateUserBackupPart.php",
                "tests/lib/nl/0475c4/8c049870_nlaCheckUserBackupArea.php",
                "tests/lib/nl/0475c4/8c049876_nlaCheckUserEEPROMArea.php",
                "tests/lib/nl/0475c4/8c049886_nlaGetCreditConf.php",
                "tests/lib/nl/0475c4/8c04988c_nlaGetCreditData.php",
                "tests/lib/nl/0475c4/8c0498f2_nlaGetCreditDataP.php",
                "tests/lib/nl/0475c4/8c049988_nlaGetCreditSound.php",
                "tests/lib/nl/0475c4/8c0499b4_nlaChangeCreditSequence.php",
                "tests/lib/nl/0475c4/8c049a9a_nlaInTestMode.php",
                "tests/lib/nl/0475c4/8c049acc_nlaExitTestMode.php",
                "tests/lib/nl/0475c4/8c049ad4_nlaGetCoinMeterCount.php",
                "tests/lib/nl/0475c4/8c049ada_nlaCreditServiceRoutine.php",
                "tests/lib/nl/0475c4/8c049b22_nlaUpdateCreditData.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/nl/0475c4.obj",
                "../build/output_test_naomi/naomi/src/lib/nl/0475c4.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/nl/049b60_coin/8c049b60_nlaJAMMACreditInit.php",
                "tests/lib/nl/049b60_coin/8c049b7e_nlaOldJAMMACoinCounter.php",
                "tests/lib/nl/049b60_coin/8c049bf0_nlaVblankFunction.php",
                "tests/lib/nl/049b60_coin/8c049cec_nlaUpdateSystemBackup.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/nl/049b60_coin.obj",
                "../build/output_test_naomi/naomi/src/lib/nl/049b60_coin.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/nl/049d8c_jvs/8c049d8c_nlaJAMMAMakeAcknowledgeIndex.php",
                "tests/lib/nl/049d8c_jvs/8c049e02_nlaJAMMAKeepCommandTail.php",
                "tests/lib/nl/049d8c_jvs/8c049e52_nlaJAMMAKeepCommandHead.php",
                "tests/lib/nl/049d8c_jvs/8c049eb8_nlaJAMMAAcknowledgeCheckSub.php",
                "tests/lib/nl/049d8c_jvs/8c049f98_nlaJAMMAAcknowledgeCheckSub2.php",
                "tests/lib/nl/049d8c_jvs/8c04a034_nlaJAMMACheckCoinCount.php",
                "tests/lib/nl/049d8c_jvs/8c04a188_nlaJAMMACheckServiceButton.php",
                "tests/lib/nl/049d8c_jvs/8c04a200_nlaJAMMAReadNoWait.php",
                "tests/lib/nl/049d8c_jvs/8c04a27a_nlaJAMMARead.php",
                "tests/lib/nl/049d8c_jvs/8c04a2ee_nlaJAMMAMakeDoubleCommand.php",
                "tests/lib/nl/049d8c_jvs/8c04a3b0_nlaJAMMAReadDoubleNoWait.php",
                "tests/lib/nl/049d8c_jvs/8c04a45c_nlaJAMMAReadDouble.php",
                "tests/lib/nl/049d8c_jvs/8c04a504_nlaJAMMASetPrimaryNode.php",
                "tests/lib/nl/049d8c_jvs/8c04a50a_jammaAccessWait.php",
                "tests/lib/nl/049d8c_jvs/8c04a534_nlaJAMMASearchNodes.php",
                "tests/lib/nl/049d8c_jvs/8c04a608_nlaJAMMAFunctionCheck.php",
                "tests/lib/nl/049d8c_jvs/8c04a960_nlaJAMMAInit.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/nl/049d8c_jvs.obj",
                "../build/output_test_naomi/naomi/src/lib/nl/049d8c_jvs.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/nl/04b1e4/8c04b1e4_jammaResetFunc.php",
                "tests/lib/nl/04b1e4/8c04b200_jammaMainIDFunc.php",
                "tests/lib/nl/04b1e4/8c04b238_jamma1Req0AckFunc.php",
                "tests/lib/nl/04b1e4/8c04b248_jamma1ReqReportOnlyAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b268_jammaAnyReqReportOnlyAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b2b4_jamma1Req1DataAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b2e8_jammaStringAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b328_jammaAnyReq1DataAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b388_jammaPlayerSwitchAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b40c_jammaChannelAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b462_jammaScreenAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b4a8_jammaHopperAckFunc.php",
                "tests/lib/nl/04b1e4/8c04b4ee_jammaCoinSlotFunc.php",
                "tests/lib/nl/04b1e4/8c04b51a_jammaAnalogOutFunc.php",
                "tests/lib/nl/04b1e4/8c04b54a_jammaPrinterOutputFunc.php",
                "tests/lib/nl/04b1e4/8c04b54e_jammaPrinterControlFunc.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/nl/04b1e4.obj",
                "../build/output_test_naomi/naomi/src/lib/nl/04b1e4.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0c3510_syMmu/8c0c3510_syMmuInit.php",
                "tests/lib/sdk/0c3510_syMmu/8c0c3518_syMmuAddEntry.php",
                "tests/lib/sdk/0c3510_syMmu/8c0c35aa_syMmuDeleteEntry.php",
                "tests/lib/sdk/0c3510_syMmu/8c0c35d0_syMmuCacheCtrl.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0c3510_syMmu.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0c3510_syMmu.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a160c_sh4tmr/8c0a160c_syTmrInit.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1632_syTmrGetCount.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a163c_syTmrDiffCount.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1642_syTmrCountToMicro.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1676_syTmrMicroToCount.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1690_syTmrInt1Set.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1694_syTmrInt1SetEx.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1712_syTmrInt1Cancel.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1768_syTmrInt1Handler.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a178c_syTmrInt2Handler.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a17b0_syTmrGenStart.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a17c0_syTmrGenStop.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a17ca_syTmrGenSetInt.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1836_syTmrGenCancelInt.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1880_syTmrGenSetClock.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a18ba_syTmrGenSetCount.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a18d4_syTmrGenGetCount.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a18de_syTmrGenCountToMicro.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a1934_syTmrGenMicroToCount.php",
                "tests/lib/sdk/0a160c_sh4tmr/8c0a19a8_syTmrGenDiffCount.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a160c_sh4tmr.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a160c_sh4tmr.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a088c_syChain/8c0a088c_syChainInit.php",
                "tests/lib/sdk/0a088c_syChain/8c0a08dc_syChainAddHandler.php",
                "tests/lib/sdk/0a088c_syChain/8c0a0a8a_syChainMasterHandler.php",
                "tests/lib/sdk/0a088c_syChain/8c0a0aae_syChainMasterHandlerPVR_V.php",
                "tests/lib/sdk/0a088c_syChain/8c0a0af8_syChainMasterHandlerPVR_H.php",
                "tests/lib/sdk/0a088c_syChain/8c0a0b1e_syChainClx1Handler.php",
                "tests/lib/sdk/0a088c_syChain/8c0a0be4_syChainDeleteHandler.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a088c_syChain.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a088c_syChain.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a0f48_sySq/8c0a0f48_sySqInit.php",
                "tests/lib/sdk/0a0f48_sySq/8c0a0ff6_sySqFinish.php",
                "tests/lib/sdk/0a0f48_sySq/8c0a103c_sySqStart.php",
                "tests/lib/sdk/0a0f48_sySq/8c0a105e_sySqEnd.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a0f48_sySq.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a0f48_sySq.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0c45e4_mpapi/8c0c45e4_mpdrv_init.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4700_mpdrv_init_ex.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c490e_frame_make.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4a12_mpdrv_frame_send.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4be2_mpdrv_frame_recv_pre.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4c24_mpdrv_frame_recv_post.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4c3a_mpdrv_frame_recv_main.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4cdc_mpdrv_exit.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4d80_mpdrv_dpf.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4dc8_mpdrv_get_device.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4dd8_mpdrv_get_deviceinfo.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4dea_mpdrv_get_portstatus.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e2c_mpdrv_stat.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e46_mpdrv_ischanged.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e56_mpdrv_recognize.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e66_mpdrv_timeout.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e72_mpdrv_get_timeout.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e82_mpdrv_swapmode.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e90_mpdrv_get_swapmode.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4e9a_mpdrv_nopcount.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4ea4_mpdrv_get_nopcount.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4eae_mpdrv_speed.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4eb8_mpdrv_get_speed.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4ec2_mpdrv_get_version.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4eda_mpdrv_debugmode.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4ee4_mpdrv_get_debugmode.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4eee_mpdrv_dreqcount.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4ef8_mpdrv_get_dreqcount.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f02_mpdrv_optimize.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f12_mpdrv_get_optimize.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f1c_mpdrv_get_lastsendaddr.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f26_mpdrv_rootplay.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f30_mpdrv_get_rootplay.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f3a_mpdrv_gunmode.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f44_mpdrv_get_gunmode.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f74_mpdrv_autoflash.php",
                "tests/lib/sdk/0c45e4_mpapi/8c0c4f7e_mpdrv_get_autoflash.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0c45e4_mpapi.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0c45e4_mpapi.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a76b0_kdapi/8c0a76b0_kdVbInHandler.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a76bc_kdDmaEndHandler0.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7724_kdExecGun.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a779e_kdVbOverHandler.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a780c_copy_device.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a784e_init_sub.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7958_kdInitSystem.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a79b2_kdInitSystemEx.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7a10_kdSendFrame.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7bf6_trigger.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7cc0_kdRecvFrame.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7ee0_kdGetDevice.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7ef2_kdGetDeviceInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7f00_kdGetPortStatus.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7f0e_kdGetStatus.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7f48_kdSetDeviceRequest.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7f6e_kdSetAllStatusRequest.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7f94_kdSetDeviceReset.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7fba_kdSetDeviceKill.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a7fe0_kdSetGetCondition.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8006_kdSetGetMediaInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a804c_kdSetBlockRead.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8078_kdSetBlockWrite.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a80ac_kdSetGetLastError.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a80d8_kdSetARControl.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a80fe_kdSetFT4Control.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8124_kdSetSetCondition.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8168_kdSetTransmitAgain.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a818e_kdSetResetPattern.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a81b4_kdGetVersion.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a81ba_kdIsChanged.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a81c0_kdRecognizeChanged.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a81c6_kdDevGetFD.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a81f6_kdDevGetControllerInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8240_kdDevGetStorageInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a82c4_kdDevGetSIPInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a830e_kdDevGetLCDInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a837a_kdDevGetTimerInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a83b4_kdDevGetGunInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a83fe_kdDevGetVibrationInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8436_kdSetDriverMode.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a84de_kdGetDriverMode.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a854c_kdGetSystemInfo.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8552_kdGetGunPosition.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a855e_kdGetGunLatchedPort.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8564_kdSetGunTrigger.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a856c_kdSetGunCallback.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a8572_kdSetHandler.php",
                "tests/lib/sdk/0a76b0_kdapi/8c0a85ec_kdSetCallback.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a76b0_kdapi.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a76b0_kdapi.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/076d4c_syhw/8c076d4c_syHwInit.php",
                "tests/lib/sdk/076d4c_syhw/8c076d7c_syHwInit2.php",
                "tests/lib/sdk/076d4c_syhw/8c076d94_syHwFinish.php",
                "tests/lib/sdk/076d4c_syhw/8c076dd6_syHwCacheFinish.php",
                "tests/lib/sdk/076d4c_syhw/8c076de6_p2_cache_set.php",
                "tests/lib/sdk/076d4c_syhw/8c076e00_hwInit.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/076d4c_syhw.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/076d4c_syhw.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/076e8c_syBt/8c076e8c_syBtExit.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/076e8c_syBt.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/076e8c_syBt.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/076ea4_syCbl/8c076ea4_syCblCheckCable.php",
                "tests/lib/sdk/076ea4_syCbl/8c076ec6_syCblCheckBroadcast.php",
                "tests/lib/sdk/076ea4_syCbl/8c076eca_syCblCheck.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/076ea4_syCbl.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/076ea4_syCbl.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a678c_gdRmc/8c0a678c_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a6794_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a67c4_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a67ca_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a67d0_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a684c_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a694a_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a69e2_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a6a12_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a6a48_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a6a7e_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a6aec_FUN.php",
                "tests/lib/sdk/0a678c_gdRmc/8c0a6b44_FUN.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a678c_gdRmc.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a678c_gdRmc.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0fb420/8c0fb420_FUN.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0fb420.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0fb420.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a75f4_knG1Smph/8c0a75f4_FUN.php",
                "tests/lib/sdk/0a75f4_knG1Smph/8c0a7624_FUN.php",
                "tests/lib/sdk/0a75f4_knG1Smph/8c0a7668_FUN.php",
                "tests/lib/sdk/0a75f4_knG1Smph/8c0a76a4_FUN.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a75f4_knG1Smph.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a75f4_knG1Smph.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a6344_pdvib/8c0a6344_pdVibIsReady.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a636a_pdVibSetStopTime.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a641e_pdVibStart.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a6508_pdVibGetInfo.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a6544_pdVibSetUnitInfo.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a6610_pdVibGetUnitInfoCallback.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a664c_pdVibEnumUnitCallback.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a66ba_pdVibEnumerateUnit.php",
                "tests/lib/sdk/0a6344_pdvib/8c0a6718_pdVibGetDirection.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a6344_pdvib.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a6344_pdvib.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0a0d50_syIntCtrl/8c0a0d50_syIntEnableInt.php",
                "tests/lib/sdk/0a0d50_syIntCtrl/8c0a0d70_syIntInit.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0a0d50_syIntCtrl.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0a0d50_syIntCtrl.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/073374_pdmain/8c073374_pdInitPeripheral.php",
                "tests/lib/sdk/073374_pdmain/8c07344c_pdInitPeripheralEx.php",
                "tests/lib/sdk/073374_pdmain/8c0734f2__pd_peripheral_set_null.php",
                "tests/lib/sdk/073374_pdmain/8c073530__pd_peripheral_set_data.php",
                "tests/lib/sdk/073374_pdmain/8c0736c4_convert_support.php",
                "tests/lib/sdk/073374_pdmain/8c0736e6__pd_peripheral_set_id.php",
                "tests/lib/sdk/073374_pdmain/8c073736__pd_peripheral_error.php",
                "tests/lib/sdk/073374_pdmain/8c07376a_pdExecPeripheralServer.php",
                "tests/lib/sdk/073374_pdmain/8c07379c_pdExecPeripheralServerUser.php",
                "tests/lib/sdk/073374_pdmain/8c073870_pdGetPeripheral.php",
                "tests/lib/sdk/073374_pdmain/8c073894_pdExitPeripheral.php",
                "tests/lib/sdk/073374_pdmain/8c0738dc_pdGetPeripheralError.php",
                "tests/lib/sdk/073374_pdmain/8c0738e6_pdGetPeripheralInfo.php",
                "tests/lib/sdk/073374_pdmain/8c0738f0_pdSetMode.php",
                "tests/lib/sdk/073374_pdmain/8c0738fc_pdGetMode.php",
                "tests/lib/sdk/073374_pdmain/8c073902_pdSetOptimize.php",
                "tests/lib/sdk/073374_pdmain/8c07390e_pdGetOptimize.php",
                "tests/lib/sdk/073374_pdmain/8c07391c_pdSetThreshold.php",
                "tests/lib/sdk/073374_pdmain/8c073926_pdGunEnter.php",
                "tests/lib/sdk/073374_pdmain/8c07394a_pdGunLeave.php",
                "tests/lib/sdk/073374_pdmain/8c073970_pdGunCheck.php",
                "tests/lib/sdk/073374_pdmain/8c073976_pdGunGetPosition.php",
                "tests/lib/sdk/073374_pdmain/8c07397c_pdGunSetFlashColor.php",
                "tests/lib/sdk/073374_pdmain/8c073988_pdGunGetFlashColor.php",
                "tests/lib/sdk/073374_pdmain/8c073996_pdGunGetLatchedPort.php",
                "tests/lib/sdk/073374_pdmain/8c0739f4_pdGunSetTrigger.php",
                "tests/lib/sdk/073374_pdmain/8c073a28_pdGunSetCallback.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/073374_pdmain.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/073374_pdmain.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/073a38_syMalloc/8c073a38_syMallocInit.php",
                "tests/lib/sdk/073a38_syMalloc/8c073a7e_syMallocChangeIF.php",
                "tests/lib/sdk/073a38_syMalloc/8c073a92_syMallocFinish.php",
                "tests/lib/sdk/073a38_syMalloc/8c073a96_syMallocStat.php",
                "tests/lib/sdk/073a38_syMalloc/8c073b06_syMalloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073b10_malloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073b1a_syMalloc_default_malloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073bd4_syFree.php",
                "tests/lib/sdk/073a38_syMalloc/8c073bde_free.php",
                "tests/lib/sdk/073a38_syMalloc/8c073be8_syMalloc_default_free.php",
                "tests/lib/sdk/073a38_syMalloc/8c073c82_syRealloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073c8c_realloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073ca0_syMalloc_default_realloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073dae_syCalloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073dc8_calloc.php",
                "tests/lib/sdk/073a38_syMalloc/8c073dd2_syMalloc_default_calloc.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/073a38_syMalloc.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/073a38_syMalloc.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0756d8_gdfs/8c0756d8_gdFsGetLE4.php",
                "tests/lib/sdk/0756d8_gdfs/8c0756fe_gdFsCheckMedia.php",
                "tests/lib/sdk/0756d8_gdfs/8c075720_gdFsSetGlobalErrG.php",
                "tests/lib/sdk/0756d8_gdfs/8c07572a_gdFsGetStatG.php",
                "tests/lib/sdk/0756d8_gdfs/8c07595c_gdFsReadWG.php",
                "tests/lib/sdk/0756d8_gdfs/8c07599a_gdFsHdlG1DmaEnd.php",
                "tests/lib/sdk/0756d8_gdfs/8c0759b4_gdFsHdlExecServer.php",
                "tests/lib/sdk/0756d8_gdfs/8c0759d4_gdFsInitSub.php",
                "tests/lib/sdk/0756d8_gdfs/8c075c2a_gdFsInit.php",
                "tests/lib/sdk/0756d8_gdfs/8c075c48_gdFsInitG.php",
                "tests/lib/sdk/0756d8_gdfs/8c075d4c_gdFsReinitG.php",
                "tests/lib/sdk/0756d8_gdfs/8c075e40_gdFsFinishG.php",
                "tests/lib/sdk/0756d8_gdfs/8c075ebc_gdFsLoadDirG.php",
                "tests/lib/sdk/0756d8_gdfs/8c075f4e_gdFsLoadDirFastG.php",
                "tests/lib/sdk/0756d8_gdfs/8c075f52_gdFsSetDirG.php",
                "tests/lib/sdk/0756d8_gdfs/8c075fd4_gdFsGetDirInfoG.php",
                "tests/lib/sdk/0756d8_gdfs/8c07601e_gdFsCreateHnG.php",
                "tests/lib/sdk/0756d8_gdfs/8c07607a_gdFsOpenG.php",
                "tests/lib/sdk/0756d8_gdfs/8c0760f2_gdFsOpenFastG.php",
                "tests/lib/sdk/0756d8_gdfs/8c076108_gdFsOpenRangeG.php",
                "tests/lib/sdk/0756d8_gdfs/8c076166_gdFsExecServerG.php",
                "tests/lib/sdk/0756d8_gdfs/8c07618a_gdFsGetGlobalErrG.php",
                "tests/lib/sdk/0756d8_gdfs/8c076192_gdFsGetWorkHnG.php",
                "tests/lib/sdk/0756d8_gdfs/8c07619a_gdFsGetSysHnG.php",
                "tests/lib/sdk/0756d8_gdfs/8c0761a2_gdFsGetDrvStatG.php",
                "tests/lib/sdk/0756d8_gdfs/8c0761ca_gdFsReqDrvStatG.php",
                "tests/lib/sdk/0756d8_gdfs/8c0761fe_gdFsEntryErrFuncAllG.php",
                "tests/lib/sdk/0756d8_gdfs/8c076240_gdFsIsTrayOpenG.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0756d8_gdfs.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0756d8_gdfs.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/076b5c_gdfsif/8c076b5c_gdFsReadW.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076b72_gdFsSetGlobalErr.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076b88_gdFsGetGlobalErr.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076ba0_gdFsInitOvl.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076bbc_gdFsReinit.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076bd2_gdFsFinish.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076bf0_gdFsCreateHn.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076c06_gdFsLoadDir.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076c1c_gdFsLoadDirFast.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076c32_gdFsSetDir.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076c48_gdFsGetDirInfo.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076c5e_gdFsOpen.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076c74_gdFsOpenFast.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076c8c_gdFsOpenRange.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076ca4_gdFsGetWorkHn.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076cba_gdFsGetSysHn.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076cd0_gdFsExecServer.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076ce6_gdFsEntryErrFuncAll.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076cfc_gdFsGetDrvStat.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076d14_gdFsReqDrvStat.php",
                "tests/lib/sdk/076b5c_gdfsif/8c076d2c_gdFsIsTrayOpen.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/076b5c_gdfsif.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/076b5c_gdfsif.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0f9f74_sd_drv_midi_set_speed/8c0f9f74_sdDrvMidiSetSpeed.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0f9f74_sd_drv_midi_set_speed.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0f9f74_sd_drv_midi_set_speed.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0c2f6c_sd_sys_set_err_callback/8c0c2f6c_sdSysSetErrCallback.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0c2f6c_sd_sys_set_err_callback.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0c2f6c_sd_sys_set_err_callback.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0fa0b8_sd_drv_pstm_set_pitch/8c0fa0b8_sdDrvPstmSetPitch.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0fa0b8_sd_drv_pstm_set_pitch.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0fa0b8_sd_drv_pstm_set_pitch.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/09f230_sd_memblk_get_stat/8c09f230_sdMemBlkGetStat.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/09f230_sd_memblk_get_stat.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/09f230_sd_memblk_get_stat.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0f9d20_sd_memblk_end_transfer_handller/8c0f9d20_sdMemBlkEndTransferHandller.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0f9d20_sd_memblk_end_transfer_handller.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0f9d20_sd_memblk_end_transfer_handller.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/09f7d4_sd_snd_mem_get_bank_stat/8c09f7d4_sdSndMemGetBankStat.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/09f7d4_sd_snd_mem_get_bank_stat.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/09f7d4_sd_snd_mem_get_bank_stat.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10a94c_sd_pstm_get_drct_lev/8c10a94c_sdPstmGetDrctLev.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10a94c_sd_pstm_get_drct_lev.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10a94c_sd_pstm_get_drct_lev.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10a9e0_sd_pstm_get_err/8c10a9e0_sdPstmGetErr.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10a9e0_sd_pstm_get_err.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10a9e0_sd_pstm_get_err.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10aaa4_sd_pstm_get_fx_lev/8c10aaa4_sdPstmGetFxLev.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10aaa4_sd_pstm_get_fx_lev.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10aaa4_sd_pstm_get_fx_lev.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10ab4c_sd_pstm_get_pan/8c10ab4c_sdPstmGetPan.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10ab4c_sd_pstm_get_pan.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10ab4c_sd_pstm_get_pan.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10abf4_sd_pstm_get_pitch/8c10abf4_sdPstmGetPitch.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10abf4_sd_pstm_get_pitch.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10abf4_sd_pstm_get_pitch.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10aca0_sd_pstm_get_total_smp_frame/8c10aca0_sdPstmGetTotalSmpFrame.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10aca0_sd_pstm_get_total_smp_frame.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10aca0_sd_pstm_get_total_smp_frame.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10ad48_sd_pstm_get_vol/8c10ad48_sdPstmGetVol.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10ad48_sd_pstm_get_vol.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10ad48_sd_pstm_get_vol.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/0fa268_sd_pstm_get_flg/8c0fa268_sdPstmGetFlg.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/0fa268_sd_pstm_get_flg.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/0fa268_sd_pstm_get_flg.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/1099f0_sd_pstm_get_cur_adr/8c1099f0_sdPstmGetCurAdr.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/1099f0_sd_pstm_get_cur_adr.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/1099f0_sd_pstm_get_cur_adr.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/109aec_sd_pstm_get_stat/8c109aec_sdPstmGetStat.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/109aec_sd_pstm_get_stat.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/109aec_sd_pstm_get_stat.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/109bdc_sd_pstm_set_base_prm/8c109bdc_sdPstmSetBasePrm.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/109bdc_sd_pstm_set_base_prm.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/109bdc_sd_pstm_set_base_prm.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/109cf0_sd_pstm_set_drct_lev/8c109cf0_sdPstmSetDrctLev.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/109cf0_sd_pstm_set_drct_lev.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/109cf0_sd_pstm_set_drct_lev.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/109e94_sd_pstm_set_fx_lev/8c109e94_sdPstmSetFxLev.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/109e94_sd_pstm_set_fx_lev.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/109e94_sd_pstm_set_fx_lev.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/109db0_sd_pstm_set_fx_ch/8c109db0_sdPstmSetFxCh.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/109db0_sd_pstm_set_fx_ch.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/109db0_sd_pstm_set_fx_ch.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/109f54_sd_pstm_set_pan/8c109f54_sdPstmSetPan.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/109f54_sd_pstm_set_pan.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/109f54_sd_pstm_set_pan.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10a290_sd_pstm_set_vol/8c10a290_sdPstmSetVol.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10a290_sd_pstm_set_vol.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10a290_sd_pstm_set_vol.obj",
            ]
        ],
        [
            "tests" => [
                "tests/lib/sdk/10a0ac_sd_pstm_set_pitch/8c10a0ac_sdPstmSetPitch.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/lib/sdk/10a0ac_sd_pstm_set_pitch.obj",
                "../build/output_test_naomi/naomi/src/lib/sdk/10a0ac_sd_pstm_set_pitch.obj",
            ]
        ],
        [
            "tests" => [
                "tests/028ce4_title/8c028ce4_rowSlideOut.php",
                "tests/028ce4_title/8c028d60_rowSlideIn.php",
                "tests/028ce4_title/8c028e00_rowShown.php",
                "tests/028ce4_title/8c028e04_drawRows.php",
                "tests/028ce4_title/8c029080_scrollBackground.php",
                "tests/028ce4_title/8c0290b8_drawLabels.php",
                "tests/028ce4_title/8c029148_drawBackground.php",
                "tests/028ce4_title/8c02920c_rankingSlideOut.php",
                "tests/028ce4_title/8c0292d0_rankingShown.php",
                "tests/028ce4_title/8c029334_rankingSlideIn.php",
                "tests/028ce4_title/8c029398_rankingFadeIn.php",
                "tests/028ce4_title/8c0293dc_rankingTask.php",
                "tests/028ce4_title/8c029448_initRanking.php",
                "tests/028ce4_title/8c0294e4_showRanking.php",
                "tests/028ce4_title/8c02951e_filterName.php",
                "tests/028ce4_title/8c02959c_finishNameEntry.php",
                "tests/028ce4_title/8c0295f0_drawName.php",
                "tests/028ce4_title/8c0296fc_drawTimer.php",
                "tests/028ce4_title/8c0297da_wheelStop.php",
                "tests/028ce4_title/8c0297f4_stepFrames.php",
                "tests/028ce4_title/8c029818_wheelStart.php",
                "tests/028ce4_title/8c029868_wheelStep.php",
                "tests/028ce4_title/8c029920_setupLetter.php",
                "tests/028ce4_title/8c029966_wheelScrollLeft.php",
                "tests/028ce4_title/8c0299de_wheelScrollRight.php",
                "tests/028ce4_title/8c029a56_wheelIdle.php",
                "tests/028ce4_title/8c029b72_wheelSettle.php",
                "tests/028ce4_title/8c029c02_drawWheel.php",
                "tests/028ce4_title/8c029c1a_drawFrame.php",
                "tests/028ce4_title/8c029caa_nameEntryFadeOut.php",
                "tests/028ce4_title/8c029d40_nameEntryConfirm.php",
                "tests/028ce4_title/8c029e5c_nameEntryInput.php",
                "tests/028ce4_title/8c02a02a_nameEntryFadeIn.php",
                "tests/028ce4_title/8c02a070_nameEntryLoading.php",
                "tests/028ce4_title/8c02a0cc_nameEntryTask.php",
                "tests/028ce4_title/8c02a138_initNameEntry.php",
                "tests/028ce4_title/8c02a260_showNameEntry.php",
                "tests/028ce4_title/8c02a2ce_TitleResetCourseVariants.php",
                "tests/028ce4_title/8c02a2da_queueCourseMacFiles.php",
                "tests/028ce4_title/8c02a490_freeGroup.php",
                "tests/028ce4_title/8c02a4a8_requestMap.php",
                "tests/028ce4_title/8c02a4e6_drawMap.php",
                "tests/028ce4_title/8c02a588_stopMapLoading.php",
                "tests/028ce4_title/8c02a678_drawStopMapStart.php",
                "tests/028ce4_title/8c02a732_stopMapStart.php",
                "tests/028ce4_title/8c02a7a4_drawStopMapReached.php",
                "tests/028ce4_title/8c02a934_stopMapReached.php",
                "tests/028ce4_title/8c02a984_drawStopMapCleared.php",
                "tests/028ce4_title/8c02aad4_stopMapCleared.php",
                "tests/028ce4_title/8c02ab1e_stopMapFadeOut.php",
                "tests/028ce4_title/8c02ab44_stopMapTask.php",
                "tests/028ce4_title/8c02ad18_initStopMap.php",
                "tests/028ce4_title/8c02ad5c_TitleShowStopMap.php",
                "tests/028ce4_title/8c02adce_freeCourseSheet.php",
                "tests/028ce4_title/8c02ae10_requestCourseSheet.php",
                "tests/028ce4_title/8c02aeb0_confirmCourse.php",
                "tests/028ce4_title/8c02aeec_scaleQuadUvs.php",
                "tests/028ce4_title/8c02af1e_drawHeader.php",
                "tests/028ce4_title/8c02af8c_drawCourseSelect.php",
                "tests/028ce4_title/8c02b0e8_moveCursor.php",
                "tests/028ce4_title/8c02b2ec_drawCursor.php",
                "tests/028ce4_title/8c02b404_steerCursor.php",
                "tests/028ce4_title/8c02b480_drawTimer.php",
                "tests/028ce4_title/8c02b510_courseSelectFadeOut.php",
                "tests/028ce4_title/8c02b5c8_courseSelectInput.php",
                "tests/028ce4_title/8c02b61c_courseSelectFadeIn.php",
                "tests/028ce4_title/8c02b674_courseSelectLoading.php",
                "tests/028ce4_title/8c02b6a4_courseSelectTask.php",
                "tests/028ce4_title/8c02b720_initCourseSelect.php",
                "tests/028ce4_title/8c02b7ba_TitleShowCourseSelect.php",
                "tests/028ce4_title/8c02b8a4_TitleLoadPromptTexture.php",
                "tests/028ce4_title/8c02b8d4_TitleDrawPrompt.php",
                "tests/028ce4_title/8c02baec_TitleDrawCredits.php",
                "tests/028ce4_title/8c02bbfc_drawFreePlay.php",
                "tests/028ce4_title/8c02bcce_drawCoinPlay.php",
                "tests/028ce4_title/8c02bcdc_TitleDrawCoinStatus.php",
                "tests/028ce4_title/8c02bcf4_setStateByCredit.php",
                "tests/028ce4_title/8c02bd74_titleLoading.php",
                "tests/028ce4_title/8c02bdf4_exportWarning.php",
                "tests/028ce4_title/8c02beac_firstLogoFadeIn.php",
                "tests/028ce4_title/8c02bee4_firstLogoShown.php",
                "tests/028ce4_title/8c02bf20_firstLogoFadeOut.php",
                "tests/028ce4_title/8c02bf5a_secondLogoFadeIn.php",
                "tests/028ce4_title/8c02bf8a_secondLogoShown.php",
                "tests/028ce4_title/8c02bfc6_secondLogoFadeOut.php",
                "tests/028ce4_title/8c02c000_thirdLogoFadeIn.php",
                "tests/028ce4_title/8c02c030_thirdLogoShown.php",
                "tests/028ce4_title/8c02c06c_thirdLogoFadeOut.php",
                "tests/028ce4_title/8c02c0b8_titleFadeIn.php",
                "tests/028ce4_title/8c02c134_busSlide.php",
                "tests/028ce4_title/8c02c1ac_flagReveal.php",
                "tests/028ce4_title/8c02c220_titleFadeInDirect.php",
                "tests/028ce4_title/8c02c290_acceptStart.php",
                "tests/028ce4_title/8c02c320_pressStart.php",
                "tests/028ce4_title/8c02c450_startPressed.php",
                "tests/028ce4_title/8c02c4ce_startPressedFadeOut.php",
                "tests/028ce4_title/8c02c580_timeOut.php",
                "tests/028ce4_title/8c02c668_freePlayStart.php",
                "tests/028ce4_title/8c02c690_titleTask.php",
                "tests/028ce4_title/8c015fd6_TitleStart.php",
            ],
            "objects" => [
                "../build/output_test_naomi/naomi/asm/matched/028ce4_title.obj",
                "../build/output_test_naomi/naomi/src/028ce4_title.obj",
            ]
        ],
    ],
];
