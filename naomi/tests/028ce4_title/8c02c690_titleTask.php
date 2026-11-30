<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $task = 0x00c0ffe0;
    private int $state = 0x00c0ffd0;

    private function state(int $freePlay, int $state): void
    {
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 0x40, $freePlay);
        $this->initUint32($this->addressOf('_var_menuState_8c1bc7a8') + 0x18, $state);
    }

    public function test_runs_the_state(): void
    {
        $this->state(0, 15);

        $this->call('_titleTask_8c02c690')->with($this->task, $this->state);

        $this->shouldCall('_pressStart_8c02c320')->with($this->task, $this->state);
    }

    public function test_free_play_checks_start_first(): void
    {
        $this->state(1, 12);

        $this->call('_titleTask_8c02c690')->with($this->task, $this->state);

        $this->shouldCall('_freePlayStart_8c02c668');
        $this->shouldCall('_busSlide_8c02c134')->with($this->task, $this->state);
    }
};
