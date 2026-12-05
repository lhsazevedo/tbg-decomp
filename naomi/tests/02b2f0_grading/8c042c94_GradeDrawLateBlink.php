<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_DRAIN_LATE_POINTS: msgSet 0x1d's banner, drawn for frames 0-14 of a
 * 28-frame cycle.
 */
return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_markTexlist_8c1bc418', 4);
        $this->setSize('_njSetTexture', 4);
        $this->setSize('_njQuadTextureStart', 4);
        $this->setSize('_njSetQuadTextureG', 4);
        $this->setSize('_njQuadTextureEnd', 4);
    }

    public function test_draws_the_banner_early_in_the_cycle(): void
    {
        $this->resolveSymbols();
        $texlist = $this->alloc(4);
        $this->initUint32($this->addressOf('_var_markTexlist_8c1bc418'), $texlist);
        $this->initUint32($this->addressOf('_var_lateBlinkTimer_8c24502c'), 13);

        $this->call('_GradeDrawLateBlink_8c042c94');

        $this->shouldWriteLongTo('_var_lateBlinkTimer_8c24502c', 14);
        $this->shouldCall('_njSetTexture')->with($texlist);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTextureG')->with(0x0a8f, 0xffffffff);
        $this->shouldCall('_drawMsgGlyphRow_8c02b2f0')
            ->with(50.0, 400.0, $this->addressOf('_init_8c04c2c8') + 4, 4);
        $this->shouldCall('_njQuadTextureEnd');
    }

    public function test_draws_nothing_late_in_the_cycle(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_lateBlinkTimer_8c24502c'), 14);

        $this->call('_GradeDrawLateBlink_8c042c94');

        $this->shouldWriteLongTo('_var_lateBlinkTimer_8c24502c', 15);
    }

    public function test_restarts_the_cycle_past_27(): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->addressOf('_var_lateBlinkTimer_8c24502c'), 27);

        $this->call('_GradeDrawLateBlink_8c042c94');

        $this->shouldWriteLongTo('_var_lateBlinkTimer_8c24502c', 28);
        $this->shouldWriteLongTo('_var_lateBlinkTimer_8c24502c', 0);
    }
};
