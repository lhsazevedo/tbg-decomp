<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * NAOMI_CHANGE_STOP_ARRIVAL_RADIUS_5: stopping within 5.0 of the stop arrives
 * (DC 3.0). The DC test covers the rest.
 */
return new class extends TestCase {
    private function resolveSymbols(): void
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3b4 + 4);
        $this->setSize('_var_driveCueState_8c2264b8', 0x1c);
        $this->setSize('_var_fuuFrame_8c1bc44c', 4);
        $this->setSize('_var_fuuLastFrame_8c1bc450', 4);
        $this->setSize('_var_fadeCompleteCallback_8c22656c', 4);
        $this->setSize('_njSqrt', 4);
        $this->setSize('_var_scratchMatrix_8c1bc46c', 0x40);
        $this->setSize('_var_fuuTexlist_8c1bc440', 4);
        $this->setSize('_var_fuuNj_8c1bc444', 4);
        $this->setSize('_var_fuuNjm_8c1bc448', 4);
        $this->setSize('_var_hudState_8c22643c', 0x40);
        $this->setSize('_var_runState_8c2285c4', 0x9c);
    }

    public function test_stoppingFourAwayArrives(): void
    {
        $this->resolveSymbols();

        $runState = $this->addressOf('_var_runState_8c2285c4');
        $bus = $this->addressOf('_var_busState_8c1bb9d0');
        $this->initUint32($runState + 0x20, 2);
        $this->initUint32($this->addressOf('_var_nextStopSegment_8c228710'), 7);
        $this->initUint32($this->addressOf('_var_fuuFrame_8c1bc44c'), unpack('L', pack('f', 0.0))[1]);
        $this->initUint32($this->addressOf('_var_fuuLastFrame_8c1bc450'), unpack('L', pack('f', 10.0))[1]);
        $this->initUint32($runState + 0x28, unpack('L', pack('f', 50.0))[1]);

        $this->initUint32($bus + 0x2b4, 0xdeadbeef);
        $this->initUint32($bus + 0x3b0, 0);
        $this->initUint32($bus + 0x3b4, 0);
        $this->initUint32($bus + 0x27c, 0); // speed 0.0
        $this->initUint32($bus + 0xf4, 0);
        $this->initUint32($bus + 0xfc, 0);

        $point = $this->addressOf('_var_nextStopPoint_8c228900');
        $this->initUint32($point + 0, unpack('L', pack('f', 4.0))[1]);
        $this->initUint32($point + 4, 0);
        $this->initUint32($point + 8, 0);

        $this->call('_StopUpdateArrival_8c02ce48')->with();

        $this->shouldCall('_njSqrt')->with(16.0)->andReturn(4.0);
        $this->shouldWriteFloat($this->addressOf('_var_fuuFrame_8c1bc44c'), 1.0);
        $this->shouldCall('_RenderQueueDraw_8c0223ea')->with(0, $this->addressOf('_drawStopMarker_8c02cd92'), 0);
        $this->shouldWriteFloat($runState + 0x28, 4.0);
        $this->shouldWriteLong($bus + 0x2b4, 3);
        $this->shouldWriteLong($runState + 0x20, 3);
        $this->shouldWriteLong($runState, 3);
        $this->shouldWriteLong($runState + 0x24, 0);
    }
};
