<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['_njPrintSize', '_njWaitVSync', '_FUN_8c0493ca', '_SbExitSystem_8c014a24',
                  '_FUN_8c048076', '_njPrint'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->setSize('_var_8c252661', 1);
        $this->setSize('_var_boardCount_8c253600', 4);
        $this->setSize('_var_boards_8c253608', 31 * 0xac);
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 0);
    }

    private function shouldStartFrame(): void
    {
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_FUN_8c0493ca');
    }

    public function test_0_is_no_error(): void
    {
        $this->resolveSymbols();

        $this->call('_showIoError_8c023d9c')->with(0);
    }

    public function test_1_no_board_forever(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 0);
        $this->initUint8($this->addressOf('_var_8c252661'), 0x10);

        $this->call('_showIoError_8c023d9c')->with(1);

        $this->shouldCall('_njPrintSize')->with(16);
        $this->shouldStartFrame();
        $this->shouldCall('_njPrint')->with(0x00020015);
        $this->shouldStartFrame();
        $this->forceStop();
    }

    public function test_2_shows_the_boards_specification(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $this->initUint8($this->addressOf('_var_8c252661'), 0x10);
        $board = $this->addressOf('_var_boards_8c253608') + 0xac;
        $this->initUint8($board + 0x94, 2);
        $this->initUint8($board + 0x95, 12);
        $this->initUint8($board + 0x96, 2);
        $this->initUint8($board + 0x97, 1);
        $this->initUint8($board + 0x98, 3);

        $this->call('_showIoError_8c023d9c')->with(2);

        $this->shouldCall('_njPrintSize')->with(16);
        $this->shouldStartFrame();
        // the formats and values go on the stack
        foreach ([6, 7, 8, 9, 10, 11, 12, 14, 15, 16] as $line) {
            $this->shouldCall('_njPrint')->with($line);
        }
        $this->shouldStartFrame();
        $this->forceStop();
    }

    public function test_3_link_errors_and_the_test_switch(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $this->initUint8($this->addressOf('_var_8c252661'), 0);

        $this->call('_showIoError_8c023d9c')->with(3);

        $this->shouldCall('_njPrintSize')->with(16);
        $this->shouldStartFrame();
        $this->shouldCall('_SbExitSystem_8c014a24');
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_njWaitVSync');
        $this->shouldCall('_FUN_8c048076');
        $this->shouldCall('_njPrint')->with(0x00000015);
        $this->shouldStartFrame();
        $this->forceStop();
    }

    public function test_error_blinks_32_frames_of_64(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), 1);
        $this->initUint8($this->addressOf('_var_8c252661'), 0x10);

        $this->call('_showIoError_8c023d9c')->with(3);

        $this->shouldCall('_njPrintSize')->with(16);
        for ($frame = 0; $frame < 33; $frame++) {
            $this->shouldStartFrame();
            if ($frame & 32) {
                $this->shouldCall('_njPrint')->with(0x000f0012);
            }
            $this->shouldCall('_njPrint')->with(0x00000015);
        }
        $this->shouldStartFrame();
        $this->forceStop();
    }
};
