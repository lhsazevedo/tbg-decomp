<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_messageTextBoxes_8c1bc404', 8);
        $this->setSize('_var_messageTextBoxIndex_8c1bc40c', 4);
    }

    /** Current textbox is [1]; [0] is a decoy. */
    private function seedBoxes(): int
    {
        $box = $this->alloc(0x14);
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404'), $this->alloc(0x14));
        $this->initUint32($this->addressOf('_var_messageTextBoxes_8c1bc404') + 4, $box);
        $this->initUint32($this->addressOf('_var_messageTextBoxIndex_8c1bc40c'), 1);
        return $box;
    }

    public function test_left_starts_past_the_right_edge(): void
    {
        $this->resolveSymbols();
        $box = $this->seedBoxes();

        $this->call('_MessageBoxScrollStart_8c04255a')->with(200, 0);

        // margin = (640 - 200) / 2 = 220
        $this->shouldWriteLong($box, 543 - 220);
    }

    public function test_right_starts_past_the_left_edge(): void
    {
        $this->resolveSymbols();
        $box = $this->seedBoxes();

        $this->call('_MessageBoxScrollStart_8c04255a')->with(200, 1);

        $this->shouldWriteLong($box, 95 - 200 - 220);
    }

    public function test_margin_rounds_toward_zero_for_text_wider_than_the_screen(): void
    {
        $this->resolveSymbols();
        $box = $this->seedBoxes();

        $this->call('_MessageBoxScrollStart_8c04255a')->with(701, 0);

        // (640 - 701) / 2 = -30
        $this->shouldWriteLong($box, 543 + 30);
    }

    public function test_other_directions_leave_the_box(): void
    {
        $this->resolveSymbols();
        $this->seedBoxes();

        $this->call('_MessageBoxScrollStart_8c04255a')->with(200, 2);
    }
};
