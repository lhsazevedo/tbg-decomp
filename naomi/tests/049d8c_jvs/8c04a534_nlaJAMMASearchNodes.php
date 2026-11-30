<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['_nlaJAMMAResetRequest', '_nlaJAMMARequest', '_nlaJAMMAAcknowledgeRequest', '_nlaJAMMAAcknowledge', '_njWaitVSync'] as $fn) {
            $this->setSize($fn, 4);
        }
    }

    private function frame(int $sense, int $error): int
    {
        $frame = $this->alloc(0x20);
        $this->initUint8($frame + 0x01, $sense);
        $this->initUint8($frame + 0x03, $error);
        $this->initUint8($frame + 0x04, 2);
        $this->initUint8($frame + 0x08, 1);
        return $frame;
    }

    private function shouldResetTheBus(): void
    {
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAResetRequest');
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAResetRequest');
        for ($i = 0; $i < 120; $i++) {
            $this->shouldCall('_njWaitVSync');
        }
    }

    /* Broadcasts "set address" (0xf1) with `node`. */
    private function shouldAddress(int $node, int $reply): void
    {
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMARequest')->do(function () use ($node) {
            $cmd = $this->registers[7]->value;
            if ($this->registers[4]->value !== 0 || $this->registers[5]->value !== 0xff
                || $this->registers[6]->value !== 2
                || $this->memory->readUInt8($cmd)->value !== 0xf1
                || $this->memory->readUInt8($cmd + 1)->value !== $node) {
                throw new \Exception("set address $node");
            }
        });
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAAcknowledgeRequest')->with(0);
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAAcknowledge')->with(0)->andReturn($reply);
    }

    public function test_addresses_boards_until_the_sense_line_settles(): void
    {
        $this->resolveSymbols();

        $this->call('_nlaJAMMASearchNodes');

        $this->shouldResetTheBus();
        $this->shouldAddress(1, $this->frame(0x8f, 0));
        $this->shouldAddress(2, $this->frame(0x8e, 0));
        $this->shouldReturn(2);
    }

    public function test_no_settle_after_31_boards(): void
    {
        $this->resolveSymbols();

        $this->call('_nlaJAMMASearchNodes');

        $this->shouldResetTheBus();
        for ($node = 1; $node <= 31; $node++) {
            $this->shouldAddress($node, $this->frame(0x8f, 0));
        }
        $this->shouldReturn(0);
    }

    public function test_no_reply(): void
    {
        $this->resolveSymbols();

        $this->call('_nlaJAMMASearchNodes');

        $this->shouldResetTheBus();
        $this->shouldAddress(1, 0);
        $this->shouldReturn(0xfffffffe);
    }

    public function test_a_bad_reply(): void
    {
        $this->resolveSymbols();

        $this->call('_nlaJAMMASearchNodes');

        $this->shouldResetTheBus();
        $this->shouldAddress(1, $this->frame(0x8e, 3));
        $this->shouldReturn(0xffffffff);
    }
};
