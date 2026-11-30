<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['__quick_evn_mvn', '_njDrawPolygon', '_njPrint'] as $fn) {
            $this->setSize($fn, 4);
        }
    }

    public function test_shows_the_board_ids_for_300_frames(): void
    {
        $this->resolveSymbols();
        $state = $this->alloc(0x30);
        $this->initUint32($state + 8, 298);

        $this->call('_idShowStep_8c024110')->with($state);

        // the four corners, copied to the frame
        $box = 0xffffb4;
        $this->shouldCall('__quick_evn_mvn');
        $this->shouldWriteLong($state + 8, 299);
        $this->shouldCall('_njDrawPolygon')->with($box, 4, 0);
        // the format and the id go on the stack
        $this->shouldCall('_njPrint')->with(0x000b001a);
        $this->shouldCall('_njPrint')->with(0x000b001b);
    }

    public function test_then_goes_back_to_the_code(): void
    {
        $this->resolveSymbols();
        $state = $this->alloc(0x30);
        $this->initUint32($state + 8, 299);

        $this->call('_idShowStep_8c024110')->with($state);

        $this->shouldCall('__quick_evn_mvn');
        $this->shouldWriteLong($state + 8, 300);
        $this->shouldWriteLong($state, 0);
        $this->shouldWriteLong($state + 4, 0);
        $this->shouldWriteLong($state + 8, 0);
    }
};
