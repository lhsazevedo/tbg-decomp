<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function initFloat(int $address, float $value): void
    {
        $this->initUint32($address, unpack('L', pack('f', $value))[1]);
    }

    private function screen(): int
    {
        foreach (['_njSetTexture', '_njQuadTextureStart', '_njSetQuadTexture', '_njQuadTextureEnd',
            '_RenderStartFadeOut_8c022b60', '_var_isFading_8c226568'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c'), 0x00c0ffe0);
        return $this->alloc(0x84);
    }

    private function shouldDraw(int $screen, bool $rows): void
    {
        $this->shouldCall('_njSetTexture')->with(0x00c0ffe0);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldCall('_drawLabels_8c0290b8')->with($screen);
        $this->shouldCall('_drawBackground_8c029148')->with($screen);
        if ($rows) {
            $this->shouldCall('_drawRows_8c028e04')->with($screen);
            $this->shouldCall('_njQuadTextureEnd');
            $this->shouldCall('_scrollBackground_8c029080')->with($screen);
        }
    }

    public function test_waits_for_the_last_row(): void
    {
        $screen = $this->screen();
        $this->initFloat($screen + 0x78, 1.0);

        $this->call('_rankingSlideIn_8c029334')->with($screen);

        $this->shouldDraw($screen, true);
        $this->shouldReturn(0);
    }

    public function test_shown_once_the_last_row_is_in(): void
    {
        $screen = $this->screen();
        $this->initFloat($screen + 0x78, 0.0);

        $this->call('_rankingSlideIn_8c029334')->with($screen);

        $this->shouldDraw($screen, true);
        $this->shouldWriteLong($screen + 0x00, 2);
        $this->shouldReturn(0);
    }
};
