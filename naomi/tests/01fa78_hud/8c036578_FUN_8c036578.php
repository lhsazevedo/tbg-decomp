<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_SEGMENT_START_CARDS: card 14 for its timer, then a fade out;
// once faded the drive starts.
return new class extends TestCase {
    private function runCard(int $phase, int $timer, int $fading): array
    {
        $this->setSize('_var_8c1d8d8c', 12);
        $this->setSize('_var_isFading_8c226568', 4);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), $fading);
        $task = $this->alloc(0x20);
        $card = $this->alloc(8);
        $this->initUint32($card, $phase);
        $this->initUint32($card + 4, $timer);

        $this->call('_FUN_8c036578')->with($task, $card);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(0.0, 0.0, -2.0, $this->addressOf('_var_8c1d8d8c'), 14);
        return [$task, $card];
    }

    public function test_counts_down(): void
    {
        [, $card] = $this->runCard(0, 5, 0);

        $this->shouldWriteLong($card + 4, 4);
    }

    public function test_starts_the_fade_when_the_timer_ends(): void
    {
        [, $card] = $this->runCard(0, 1, 0);

        $this->shouldWriteLong($card + 4, 0);
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(3);
        $this->shouldWriteLong($card, 1);
    }

    public function test_waits_for_the_fade(): void
    {
        $this->runCard(1, 0, 1);
    }

    public function test_starts_the_drive_once_faded(): void
    {
        [$task] = $this->runCard(1, 0, 0);

        $this->shouldCall('_TaskUninstall_8c014b66')->with($task);
        $this->shouldCall('_GameEnterDrive_8c01306e');
        $this->shouldCall('_InputPollDrive_8c012970');
    }
};
