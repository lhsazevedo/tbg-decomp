<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_messageTextBoxes_8c1bc404', 8);
        $this->setSize('_TxtDestroyTextBox_8c015410', 4);
        $this->setSize('_TxtDestroy_8c01529c', 4);
    }

    public function test_already_freed_is_a_noop(): void
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404'), 0xffffffff);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404') + 4, 0xffffffff);
        $this->initUint32($this->addressOf('_var_messageTextBoxIndex_8c1bc40c'), 0);

        $this->call('_MessageBoxFreeTextboxes_8c02af32');
    }

    public function test_existing_pair_is_destroyed(): void
    {
        $this->resolveSymbols();

        $box0 = $this->alloc(4);
        $box1 = $this->alloc(4);

        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404'), $box0);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404') + 4, $box1);
        $this->initUint32($this->addressOf('_var_messageTextBoxIndex_8c1bc40c'), 1);

        $this->call('_MessageBoxFreeTextboxes_8c02af32');

        $box1Addr = $this->addressOf('_var_messageTextBoxes_8c1bc404') + 4;
        $indexAddr = $this->addressOf('_var_messageTextBoxIndex_8c1bc40c');

        $this->shouldCall('_TxtDestroyTextBox_8c015410')->with($box0);
        $this->shouldCall('_TxtDestroyTextBox_8c015410')->with($box1);
        $this->shouldCall('_TxtDestroy_8c01529c')
            ->do(function () use ($box1Addr, $box1, $indexAddr) {
                // Bug-for-bug with the original asm: only [0] is reset. [1] and
                // Index are intentionally left stale.
                $b = $this->memory->readUInt32($box1Addr)->value;
                $index = $this->memory->readUInt32($indexAddr)->value;
                if ($b !== $box1 || $index !== 1) {
                    throw new RuntimeException(sprintf(
                        'var_messageTextBoxes[1]/Index were reset (%08x/%d); only [0] should be',
                        $b, $index,
                    ));
                }
            });
        $this->shouldWriteLongTo('_var_messageTextBoxes_8c1bc404', 0xffffffff);
    }
};
