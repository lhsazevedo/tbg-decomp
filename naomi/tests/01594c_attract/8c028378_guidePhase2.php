<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ATTRACT_GUIDE: a bobbing arrow at the door switch, blinking sprite 11, the prompt scrolling; once it has wrapped, the demo moves on.
return new class extends TestCase {
    private function res(): int
    {
        return $this->addressOf('_var_8c1d9094') + 4;
    }

    private function state(int $timer, int $blink, int $bob, float $offset): int
    {
        $state = $this->alloc(0x2c);
        $this->initUint32($state + 0x04, 0);
        $this->initUint32($state + 0x0c, $timer);
        $this->initUint32($state + 0x10, $blink);
        $this->initUint32($state + 0x14, $bob);
        $this->initUint32($state + 0x18, unpack('L', pack('f', $offset))[1]);
        $this->initUint32($state + 0x1c, 7);
        return $state;
    }

    private function draw(float $x, float $y, float $pri, int $id): void
    {
        $this->shouldCall('_SpriteDraw_8c014f54')->with($x, $y, $pri, $this->res(), $id);
    }

    // init_guideTexts_8c061fdc's Shift-JIS strings.
    private const TEXTS = [
        "\x8f\xe6\x82\xe8\x8d~\x82\xe8\x82\xaa\x8fI\x97\xb9\x82\xb5\x82\xbd\x82\xe7\x81A\x83h\x83A\x82\xf0\x92\xf7\x82\xdf\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
        "\x83A\x83N\x83Z\x83\x8b\x82\xf0\x93\xa5\x82\xf1\x82\xc5\x81A\x94\xad\x90i\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
        "<R>\x88\xc0\x91S\x89^\x93]<D>",
        "\x8e\xd4\x93\xe0\x82\xc9\x83A\x83i\x83E\x83\x93\x83X\x82\xf0\x97\xac\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
        "\x83E\x83B\x83\x93\x83J\x81[\x82\xf0\x8d\xb6\x82\xc9\x93|\x82\xb5\x81A\x92\xe2\x8e\xd4\x82\xcc\x8d\x87\x90}\x82\xf0\x82\xbe\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
        "\x83u\x83\x8c\x81[\x83L\x82\xf0\x93\xa5\x82\xf1\x82\xc5\x81A\x92\xe2\x97\xaf\x8f\x8a\x93\xe0\x82\xc9\x92\xe2\x8e\xd4\x82\xb5\x82\xdc\x82\xb5\x82\xe5\x82\xa4",
    ];

    private function nextText(int $state, int $text, int $dir, int $width): void
    {
        $this->shouldCall('_MessageBoxSetText_8c02aefc')->with(self::TEXTS[$text])->andReturn($width);
        $this->shouldWriteLong($state + 0x1c, $width);
        $this->shouldCall('_MessageBoxScrollStart_8c04255a')->with($width * 32, $dir);
        $this->shouldCall('_nextPhase_8c0282d6')->with($state);
    }

    private function scroll(): void
    {
        $this->shouldCall('_MessageBoxScroll_8c042592')->with(0, -5, 0, 7 * 32);
    }

    public function test_bobs_up_and_blinks(): void
    {
        $state = $this->state(0, 0, 0, 2.0);

        $this->call('_guidePhase2_8c028378')->with($state);

        $this->shouldWriteLong($state + 0x14, 1);
        $this->shouldWriteFloat($state + 0x18, 3.0);
        $this->draw(564.0, 275.0, -3.0, 5);
        $this->shouldWriteLong($state + 0x10, 1);
        $this->draw(0.0, 0.0, -3.0, 11);
        $this->draw(0.0, 0.0, -3.5, 6);
        $this->scroll();
        $this->shouldWriteLong($state + 0x0c, 1);
        $this->shouldReturn(0);
    }

    public function test_bobs_down_and_unfreezes_once_wrapped(): void
    {
        $state = $this->state(30, 12, 12, 2.0);

        $this->call('_guidePhase2_8c028378')->with($state);

        $this->shouldWriteLong($state + 0x14, 13);
        $this->shouldWriteFloat($state + 0x18, 1.0);
        $this->draw(564.0, 273.0, -3.0, 5);
        $this->shouldWriteLong($state + 0x10, 13);
        $this->draw(0.0, 0.0, -3.5, 6);
        $this->scroll();
        $this->shouldWriteLong($state + 0x0c, 31);
        $this->shouldCall('_MessageBoxScrollWrapped_8c042554')->andReturn(1);
        $this->shouldWriteLong($state + 0x0c, 30);
        $this->shouldWriteLong($state + 0x08, 0);
        $this->shouldCall('_nextPhase_8c0282d6')->with($state);
        $this->shouldReturn(0);
    }

    public function test_wraps_both_counters(): void
    {
        $state = $this->state(0, 18, 18, 0.0);

        $this->call('_guidePhase2_8c028378')->with($state);

        $this->shouldWriteLong($state + 0x14, 19);
        $this->shouldWriteLong($state + 0x14, 0);
        $this->draw(564.0, 272.0, -3.0, 5);
        $this->shouldWriteLong($state + 0x10, 19);
        $this->shouldWriteLong($state + 0x10, 0);
        $this->draw(0.0, 0.0, -3.5, 6);
        $this->scroll();
        $this->shouldWriteLong($state + 0x0c, 1);
        $this->shouldReturn(0);
    }
};
