<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_messageTextBoxes_8c1bc404', 8);
        $this->setSize('_var_messageTextBoxIndex_8c1bc40c', 4);
    }

    /** Current textbox is [1] at (x, 100); [0] is a decoy. */
    private function seedBox(int $x): int
    {
        $box = $this->alloc(0x14);
        $this->initUint32($box, $x);
        $this->initUint32($box + 4, 100);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404'), $this->alloc(0x14));
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404') + 4, $box);
        $this->initUint32($this->addressOf('_var_messageTextBoxIndex_8c1bc40c'), 1);
        $this->initUint32($this->addressOf('_var_scrollWrapped_8c244edc'), 0xcafe);
        return $box;
    }

    // width 200: margin = (640 - 200) / 2 = 220

    public function test_left_moves_while_on_screen(): void
    {
        $this->resolveSymbols();
        // x + width + margin == 95: not yet off screen
        $box = $this->seedBox(95 - 200 - 220);

        $this->call('_MessageBoxScroll_8c042592')->with(0, -3, 2, 200);

        $this->shouldWriteLongTo('_var_scrollWrapped_8c244edc', 0);
        $this->shouldWriteLong($box, 95 - 200 - 220 - 3);
        $this->shouldWriteLong($box + 4, 102);
    }

    public function test_left_wraps_to_the_right_edge_once_off_screen(): void
    {
        $this->resolveSymbols();
        $box = $this->seedBox(94 - 200 - 220);

        $this->call('_MessageBoxScroll_8c042592')->with(0, -3, 2, 200);

        $this->shouldWriteLongTo('_var_scrollWrapped_8c244edc', 0);
        $this->shouldWriteLong($box, 543 - 220);
        $this->shouldWriteLongTo('_var_scrollWrapped_8c244edc', 1);
        $this->shouldWriteLong($box, 543 - 220 - 3);
        $this->shouldWriteLong($box + 4, 102);
    }

    public function test_right_moves_while_on_screen(): void
    {
        $this->resolveSymbols();
        $box = $this->seedBox(543);

        $this->call('_MessageBoxScroll_8c042592')->with(1, 3, -2, 200);

        $this->shouldWriteLongTo('_var_scrollWrapped_8c244edc', 0);
        $this->shouldWriteLong($box, 546);
        $this->shouldWriteLong($box + 4, 98);
    }

    public function test_right_wraps_to_the_left_edge_once_off_screen(): void
    {
        $this->resolveSymbols();
        $box = $this->seedBox(544);

        $this->call('_MessageBoxScroll_8c042592')->with(1, 3, -2, 200);

        $this->shouldWriteLongTo('_var_scrollWrapped_8c244edc', 0);
        $this->shouldWriteLong($box, 220 + 95);
        $this->shouldWriteLongTo('_var_scrollWrapped_8c244edc', 1);
        $this->shouldWriteLong($box, 220 + 95 + 3);
        $this->shouldWriteLong($box + 4, 98);
    }

    public function test_other_directions_only_move(): void
    {
        $this->resolveSymbols();
        $box = $this->seedBox(-1000);

        $this->call('_MessageBoxScroll_8c042592')->with(2, 5, 7, 200);

        $this->shouldWriteLong($box, -995);
        $this->shouldWriteLong($box + 4, 107);
    }
};
