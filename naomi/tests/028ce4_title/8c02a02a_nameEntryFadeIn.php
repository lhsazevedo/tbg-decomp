<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function entry(int $fading): int
    {
        foreach (['_njSetTexture', '_njQuadTextureStart', '_njSetQuadTexture', '_njQuadTextureEnd',
            '_var_isFading_8c226568'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), $fading);
        $this->initUint32($this->addressOf('_var_rankingSheet_8c1d912c'), 0x00c0ffe4);
        $entry = $this->alloc(0xc4);
        $this->initUint32($entry + 0x00, 1);
        return $entry;
    }

    private function shouldDraw(int $entry): void
    {
        $this->shouldCall('_njSetTexture')->with(0x00c0ffe4);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldCall('_drawFrame_8c029c1a')->with($entry);
        $this->shouldCall('_drawWheel_8c029c02')->with($entry);
        $this->shouldCall('_drawTimer_8c0296fc')->with($entry);
        $this->shouldCall('_drawName_8c0295f0')->with($entry);
        $this->shouldCall('_njQuadTextureEnd');
        $this->shouldReturn(0);
    }

    public function test_fading(): void
    {
        $entry = $this->entry(1);

        $this->call('_nameEntryFadeIn_8c02a02a')->with($entry);

        $this->shouldDraw($entry);
    }

    public function test_faded_in(): void
    {
        $entry = $this->entry(0);

        $this->call('_nameEntryFadeIn_8c02a02a')->with($entry);

        $this->shouldWriteLong($entry + 0x00, 2);
        $this->shouldDraw($entry);
    }
};
