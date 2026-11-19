<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_messageTextBoxes_8c1bc404', 8);
        $this->setSize('_TxtPrepareTextBoxLayout_8c01543a', 4);
    }

    public function test_toggles_index_from_0_to_1_and_lays_out_box1(): void
    {
        $this->resolveSymbols();

        $box0 = $this->alloc(4);
        $box1 = $this->alloc(4);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404'), $box0);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404') + 4, $box1);
        $this->initUint32($this->addressOf('_var_messageTextBoxIndex_8c1bc40c'), 0);

        $string = $this->allocString('hello');

        $this->call('_MessageBoxSetText_8c02aefc')
            ->with($string);

        $this->shouldWriteLongTo('_var_messageTextBoxIndex_8c1bc40c', 1);

        $this->shouldCall('_TxtPrepareTextBoxLayout_8c01543a')
            ->with($box1, $string)
            ->andReturn(5);

        $this->shouldReturn(5);
    }

    public function test_toggles_index_from_1_to_0_and_lays_out_box0(): void
    {
        $this->resolveSymbols();

        $box0 = $this->alloc(4);
        $box1 = $this->alloc(4);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404'), $box0);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404') + 4, $box1);
        $this->initUint32($this->addressOf('_var_messageTextBoxIndex_8c1bc40c'), 1);

        $string = $this->allocString('world');

        $this->call('_MessageBoxSetText_8c02aefc')
            ->with($string);

        $this->shouldWriteLongTo('_var_messageTextBoxIndex_8c1bc40c', 0);

        $this->shouldCall('_TxtPrepareTextBoxLayout_8c01543a')
            ->with($box0, $string)
            ->andReturn(3);

        $this->shouldReturn(3);
    }
};
