<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    // the ID buffer in the frame, measured
    private int $id = 0xffff64;

    public function test_keeps_the_io_board_id(): void
    {
        $ioid = $this->addressOf('_nlaOldJAMMAIOID');
        $id = $this->id;
        $name = $this->alloc(4);
        foreach ([0x4e, 0x41, 0x4d, 0] as $i => $byte) {
            $this->initUint8($name + $i, $byte);
        }

        $this->call('_FUN_8c0494d6');
        $this->shouldWriteByte($this->addressOf('_nlaOutput6149PortD'), 0);
        $this->shouldWriteByte($this->addressOf('_nlaOutput6149PortE'), 0);
        $this->shouldWriteByte($this->addressOf('_nlaOutput6149PortF'), 0);
        $this->shouldWriteByte($this->addressOf('_nlaOutput6149DirC'), 0x77);
        $this->shouldCall('_FUN_8c048484');
        $this->shouldCall('_nlaOldJAMMAAccess');
        $this->shouldCall('_FUN_8c048484');
        $this->shouldCall('_nlaOldJAMMAAccess');
        $this->shouldCall('_FUN_8c048484');
        $this->shouldCall('_FUN_8c049460')->with($id)->do(function () use ($id, $name) {
            for ($i = 0; $i < 4; $i++) {
                $this->memory->writeUInt8($id + $i, $this->readUInt8($name + $i));
            }
        });
        for ($i = 0; $i < 128; $i++) {
            $this->shouldWriteByte($ioid + $i, 0);
        }
        // up to and with the terminator
        foreach ([0x4e, 0x41, 0x4d, 0] as $i => $byte) {
            $this->shouldWriteByte($ioid + $i, $byte);
        }
    }
};
