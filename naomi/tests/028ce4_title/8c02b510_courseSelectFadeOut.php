<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $texlist = 0x00c0ffd0;

    private function select(int $moving): int
    {
        $this->setSize('_var_isFading_8c226568', 4);
        $select = $this->alloc(0x7c);
        $this->initUint32($select + 0x04, $this->texlist);
        $this->initUint32($select + 0x18, $moving);
        $this->initUint32($select + 0x28, 4);
        return $select;
    }

    private function shouldDraw(int $select): void
    {
        $this->shouldCall('_njSetTexture')->with($this->texlist);
        $this->shouldCall('_njQuadTextureStart')->with(1);
        $this->shouldCall('_njSetQuadTexture')->with(0, 0xffffffff);
        $this->shouldCall('_drawCourseSelect_8c02af8c')->with($select);
        $this->shouldCall('_drawTimer_8c02b480')->with($select);
        $this->shouldCall('_njQuadTextureEnd');
        $this->shouldCall('_drawHeader_8c02af1e')->with($select);
    }

    public function test_done_once_faded(): void
    {
        $select = $this->select(0);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);

        $this->call('_courseSelectFadeOut_8c02b510')->with($select);

        $this->shouldCall('_CabinetReleaseTexture_8c023f7e')->with($select + 0x38);
        $this->shouldReturn(1);
    }

    public function test_blinks_while_fading(): void
    {
        $select = $this->select(0);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $this->call('_courseSelectFadeOut_8c02b510')->with($select);

        $this->shouldWriteLong($select + 0x28, 5);
        $this->shouldDraw($select);
        $this->shouldCall('_drawCursor_8c02b2ec')->with($select);
        $this->shouldReturn(0);
    }

    public function test_moving_cursor(): void
    {
        $select = $this->select(1);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);

        $this->call('_courseSelectFadeOut_8c02b510')->with($select);

        $this->shouldWriteLong($select + 0x28, 5);
        $this->shouldDraw($select);
        $this->shouldCall('_moveCursor_8c02b0e8')->with($select);
        $this->shouldReturn(0);
    }
};
