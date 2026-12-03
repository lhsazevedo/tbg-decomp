<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(int $wrk): void
    {
        $this->setSize('_sdgWrkPtr', 4);
        $this->initUint32($this->addressOf('_sdgWrkPtr'), $wrk);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(0);
        $port = $this->alloc(4);

        $this->call('_sdDrvMidiSetSpeed')->with($port, 0x10);

        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdDrvMidiSetSpeed'), 0x0d000001);
        $this->shouldReturn(0x0d000001);
    }

    public function test_fails_on_a_null_port(): void
    {
        $this->resolveSymbols($this->alloc(4));

        $this->call('_sdDrvMidiSetSpeed')->with(0, 0x10);

        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdDrvMidiSetSpeed'), 0x07000103);
        $this->shouldReturn(0x07000103);
    }

    public function test_sends_the_speed_biased_by_0x8000(): void
    {
        $this->resolveSymbols($this->alloc(4));
        $port = $this->alloc(4);
        $this->initUint8($port, 3);
        $cmd = $this->addressOf('_hostCmd');

        $this->call('_sdDrvMidiSetSpeed')->with($port, -0x1234);

        $this->shouldWriteLong($cmd, 7);
        $this->shouldWriteByte($cmd + 4, 3);
        // -0x1234 + 0x8000 = 0x6dcc
        $this->shouldWriteByte($cmd + 6, 0xcc);
        $this->shouldWriteByte($cmd + 7, 0x6d);
        $this->shouldCall('_sdHostCmdSet')->with($cmd)->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_reports_a_host_command_error(): void
    {
        $this->resolveSymbols($this->alloc(4));
        $port = $this->alloc(4);
        $this->initUint8($port, 1);
        $cmd = $this->addressOf('_hostCmd');

        $this->call('_sdDrvMidiSetSpeed')->with($port, 0);

        $this->shouldWriteLong($cmd, 7);
        $this->shouldWriteByte($cmd + 4, 1);
        $this->shouldWriteByte($cmd + 6, 0x00);
        $this->shouldWriteByte($cmd + 7, 0x80);
        $this->shouldCall('_sdHostCmdSet')->with($cmd)->andReturn(0x0a000001);
        $this->shouldCall('_sdSysErrTrap')->with($this->addressOf('_sdDrvMidiSetSpeed'), 0x0a000001);
        $this->shouldReturn(0x0a000001);
    }
};
