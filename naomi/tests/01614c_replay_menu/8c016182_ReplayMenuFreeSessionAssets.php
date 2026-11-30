<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_vibport_8c1ba354', 4);
        $this->setSize('_var_currentCourse_8c1bb868', 0x54);
        $this->setSize('_var_isAttractDemo_8c1bb8d4', 4);
        $this->setSize('_var_demoBuf_8c1ba3c4', 4);
        $this->setSize('_var_vmGameBuf_8c1bc454', 4);
    }

    /** Seeds a loaded course; returns its owned buffers in free order. */
    private function seedCourse(int $isAttractDemo): array
    {
        $this->initUint32($this->addressOf('_var_vibport_8c1ba354'), -1);
        $this->initUint32($this->addressOf('_var_demoBuf_8c1ba3c4'), -1);
        $this->initUint32($this->addressOf('_var_vmGameBuf_8c1bc454'), -1);
        $this->initUint32($this->addressOf('_var_isAttractDemo_8c1bb8d4'), $isAttractDemo);

        $course = $this->addressOf('_var_currentCourse_8c1bb868');
        $buffers = [];
        // atariBus .. macSignal (lineNodes_0x0c is borrowed), tileLayers[5], relineBus
        foreach ([0x04, 0x08, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38,
                  0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50] as $offset) {
            $buffers[$offset] = 0x8c300000 + $offset * 0x100;
            $this->initUint32($course + $offset, $buffers[$offset]);
        }
        return $buffers;
    }

    private function shouldFreeUpToCourse(): void
    {
        $this->shouldCall('_SndStopAllAdx_8c010c7c');
        $this->shouldCall('_sdMidiStopAll');
        $this->shouldCall('_CabinetVibReset_8c0243a2');
        $this->shouldCall('_ReplayMenuUninstallDrive_8c01614c');
        $this->shouldCall('_TaskUninstallGroup_8c014ab4')->with($this->addressOf('_var_tasks_8c1ba3c8'));
        $this->shouldCall('_MessageBoxFreeAssets_8c02adee');
        $this->shouldCall('_SceneObjectsFreeAssetRequests_8c029cfe');
        $this->shouldCall('_RouteFreePedestrianAssets_8c013ee4');
        $this->shouldCall('_RouteFreeAllModels_8c013dae');
        $this->shouldCall('_AsqFreeModels_8c0120fe')->with($this->addressOf('_var_routeModels_8c1bc3ec'));
        $this->shouldCall('_AsqFreeModels_8c0120fe')->with($this->addressOf('_var_segmentModels_8c1bc3f0'));
        $this->shouldCall('_AsqFreeModels_8c0120fe')->with($this->addressOf('_var_trafficModels_8c1bc3f4'));
        $this->shouldCall('_TileStreamTeardown_8c021724');
        $this->shouldCall('_RouteFreeVehicleAssets_8c013b5a');
    }

    private function shouldFreeTheRest(): void
    {
        $this->shouldWriteLong($this->addressOf('_var_currentCourse_8c1bb868') + 0x04, -1);
        $this->shouldCall('_ResGroupFreeAll_8c016108');
        $this->shouldCall('_FileSelectFreeBuffers_8c0187d0');
        $this->shouldCall('_VmSelectFreeAndClear_8c019504');
    }

    public function test_frees_the_reline_bus(): void
    {
        $this->resolveSymbols();
        $buffers = $this->seedCourse(0);

        $this->call('_ReplayMenuFreeSessionAssets_8c016182');

        $this->shouldFreeUpToCourse();
        foreach ($buffers as $buffer) {
            $this->shouldCall('_syFree')->with($buffer);
        }
        $this->shouldFreeTheRest();
    }

    public function test_attract_demo_has_no_reline_bus(): void
    {
        $this->resolveSymbols();
        $buffers = $this->seedCourse(1);
        unset($buffers[0x50]);

        $this->call('_ReplayMenuFreeSessionAssets_8c016182');

        $this->shouldFreeUpToCourse();
        foreach ($buffers as $buffer) {
            $this->shouldCall('_syFree')->with($buffer);
        }
        $this->shouldFreeTheRest();
    }
};
