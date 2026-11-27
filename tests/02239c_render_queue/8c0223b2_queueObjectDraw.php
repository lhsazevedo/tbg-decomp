<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_queues_entry(): void {
        $countBase = $this->addressOf('_var_drawCommandCount_8c226570');
        $this->initUint32($countBase, 0);
        $this->initUint32($countBase + 4, 7);
        $this->initUint32($countBase + 8, 0);

        $cmdBase = $this->addressOf('_var_drawCommands_8c22657c') + 1 * 0x800 + 7 * 0x10;

        $this->call('_queueObjectDraw_8c0223b2')
            ->with(1, 3, 0xaaaa00, 0xbbbb00, 0xcccc00);

        $this->shouldWriteLong($cmdBase, 3);
        $this->shouldWriteLong($cmdBase + 4, 0xaaaa00);
        $this->shouldWriteLong($cmdBase + 8, 0xbbbb00);
        $this->shouldWriteLong($cmdBase + 12, 0xcccc00);
        $this->shouldWriteLong($countBase + 4, 8);
    }

    public function test_drops_entry_when_layer_full(): void {
        $countBase = $this->addressOf('_var_drawCommandCount_8c226570');
        $this->initUint32($countBase, 0x80);
        $this->initUint32($countBase + 4, 0);
        $this->initUint32($countBase + 8, 0);

        $this->call('_queueObjectDraw_8c0223b2')
            ->with(0, 3, 0xaaaa00, 0xbbbb00, 0xcccc00);

        $this->forceStop();
    }
};
