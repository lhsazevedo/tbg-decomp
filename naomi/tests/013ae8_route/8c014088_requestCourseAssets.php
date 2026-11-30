<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_COURSES: the operator's schedule picks the config's
// ukn_0x0c; NAOMI_CHANGE_COMMON_DIR: Shinjuku and Wangan share \COMMON;
// NAOMI_CHANGE_RELINE_BUS: outside the attract demo, Shinjuku and Wangan
// request their reline bus; NAOMI_CHANGE_ARCADE_MAC_FILES: only the demo
// requests the mac files.
return new class extends TestCase {
    /** CourseConfig's filename fields from atariBusFile_0x1c on; null is lineNodes_0x24. */
    private const FILES = [
        'atari_bus', 'line_bus', null, 'attr_bus', 'attr_mark', 'atari_cpu',
        'line_cpu', 'attr_cpu', 'mac_cpu1', 'atari_hum', 'line_hum',
        'mac_hum_g0', 'mac_hum_m0', 'mac_signal',
        'tile0', 'tile1', 'tile2', 'tile3', 'tile4',
    ];

    public function test_shinjukuDay_requestsRelineBus(): void
    {
        $this->assertCourse(0, 0, 0, 1, "\\COMMON", "\\SD_PVR", "s_reline_bus.dat");
    }

    public function test_wanganNight_requestsRelineBus(): void
    {
        $this->assertCourse(1, 2, 0, 0, "\\COMMON", "\\WN_PVR", "w_reline_bus.dat");
    }

    public function test_omeDay_noRelineBus(): void
    {
        $this->assertCourse(2, 0, 0, 2, "\\OD_COMMON", "\\OD_PVR", null);
    }

    public function test_attractDemo_requestsMacFiles(): void
    {
        $this->assertCourse(0, 2, 1, 1, "\\COMMON", "\\SN_PVR", null);
    }

    private function assertCourse(
        int $route,
        int $timeOfDay,
        int $attractDemo,
        int $schedule,
        string $common,
        string $pvr,
        ?string $reline
    ): void {
        foreach ([
            '_var_currentCourse_8c1bb868' => 0x54,
            '_var_routeModels_8c1bc3ec' => 4,
            '_var_isAttractDemo_8c1bb8d4' => 4,
            '_AsqRequestNj_8c011492' => 4,
            '_AsqRequestDat_8c011182' => 4,
            '_AsqRequestModels_8c012030' => 4,
        ] as $sym => $size) {
            $this->setSize($sym, $size);
        }

        $courseId = 7;
        $course = $this->addressOf('_var_currentCourse_8c1bb868');
        $this->initUint32($course + 0x00, $courseId);
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $attractDemo);

        $schedules = $this->alloc(4 * 3);
        for ($i = 0; $i < 3; $i++) {
            $this->initUint32($schedules + 4 * $i, 0x8c3a0000 + $i * 0x100);
        }

        $config = $this->alloc(0x6c);
        $this->initUint32($config + 0x00, $route);
        $this->initUint32($config + 0x04, $timeOfDay);
        $this->initUint32($config + 0x0c, 0xdeadbeef);
        $this->initUint32($config + 0x10, 0x8c3b0000); // sceneParams_0x10
        $lineNodes = 0x8c3c0000;
        foreach (self::FILES as $k => $file) {
            $this->initUint32($config + 0x1c + 4 * $k,
                $file === null ? $lineNodes : $this->allocString("$file.dat"));
        }
        $this->initUint32($config + 0x68, $schedules);
        $this->initUint32($this->addressOf('_init_courseTable_8c043ca4') + 4 * $courseId, $config);

        $settings = $this->allocStruct(8);
        $this->initUint32($settings->address + 0, $schedule);
        $this->initUint8($settings->address + 4, 0x7f);
        $this->initUint8($settings->address + 5, 0x7f);
        $this->initUint16($settings->address + 6, 0x7fff);

        $this->call('_requestCourseAssets_8c014088');

        $this->shouldWriteLong($this->addressOf('_var_currentCourseConfig_8c18ad18'), $config);
        $this->shouldWriteLong($this->addressOf('_var_route_8c18ad1c'), $route);
        $this->shouldWriteLong($this->addressOf('_var_timeOfDay_8c18ad20'), $timeOfDay);
        $this->shouldWriteLong($this->addressOf('_var_sceneParams_8c18ad24'), 0x8c3b0000);
        $this->shouldCall('_CabinetGetOperatorSettings_8c0249be')->andReturn($settings);
        $this->shouldWriteLong($config + 0x0c, 0x8c3a0000 + $schedule * 0x100);

        $commonDir = $this->addressOf('_var_commonDir_8c18ad6c');
        $this->shouldCall('_strcpy')->with($commonDir, $common);
        $this->shouldCall('_strcpy')->with($this->addressOf('_var_pvrDir_8c18ad4c'), $pvr);
        $this->shouldCall('_strcpy')->with($this->addressOf('_var_commonDirCopy_8c18ad8c'), $commonDir);
        $this->shouldCall('_strcpy')->with($this->addressOf('_var_datDir_8c18ad2c'), $commonDir);

        $this->shouldRequestNj($course, 'atari_bus');
        $this->shouldRequestNj($course, 'line_bus');
        if ($reline !== null) {
            $this->shouldCall('_AsqRequestNj_8c011492')->with($commonDir, $reline, $course + 0x50, 0);
        }
        $this->shouldWriteLong($course + 0x0c, $lineNodes);
        foreach (['attr_bus', 'attr_mark', 'atari_cpu', 'line_cpu', 'attr_cpu'] as $file) {
            $this->shouldRequestNj($course, $file);
        }
        if ($attractDemo) {
            foreach (['mac_cpu1', 'mac_signal', 'mac_hum_g0', 'mac_hum_m0'] as $file) {
                $this->shouldCall('_AsqRequestDat_8c011182')->with(
                    $commonDir, "$file.dat", $this->dest($course, $file));
            }
        }
        $this->shouldRequestNj($course, 'atari_hum');
        $this->shouldCall('_AsqRequestNj_8c011492')->with(
            $commonDir, "line_hum.dat", 0, $this->dest($course, 'line_hum'));
        foreach (['tile0', 'tile1', 'tile2', 'tile3', 'tile4'] as $file) {
            $this->shouldRequestNj($course, $file);
        }

        $this->shouldCall('_requestVehicleAssets_8c013ae8');
        $this->shouldCall('_AsqRequestModels_8c012030')
            ->with($commonDir, $this->addressOf('_init_signalModelFiles_8c0440dc'), 0x10)
            ->andReturn(0x8cff0000);
        $this->shouldWriteLong($this->addressOf('_var_routeModels_8c1bc3ec'), 0x8cff0000);
    }

    /** The CurrentCourse field a config filename field loads into. */
    private function dest(int $course, string $file): int
    {
        return $course + 0x04 + 4 * array_search($file, self::FILES, true);
    }

    private function shouldRequestNj(int $course, string $file): void
    {
        $this->shouldCall('_AsqRequestNj_8c011492')->with(
            $this->addressOf('_var_commonDir_8c18ad6c'), "$file.dat", $this->dest($course, $file), 0);
    }
};
