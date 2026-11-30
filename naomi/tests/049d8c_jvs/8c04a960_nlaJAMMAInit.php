<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['_nlaJAMMAAutoCommandEntry', '_nlaJAMMAAutoCommandHeadRequest', '_nlaJAMMAOldRead', '_nlaInitOldJAMMA'] as $fn) {
            $this->setSize($fn, 4);
        }
    }

    private function shouldClearEverything(): void
    {
        $this->shouldWriteLongTo('_nlaSystemBackupUpdateFlag', 0);
        $this->shouldWriteLongTo('_nlaJAMMAErrorAcknowledge', 0);
        $this->shouldWriteLongTo('_nlaJAMMAErrorReport', 0);
        for ($i = 0; $i < 31; $i++) {
            for ($j = 0; $j < 8; $j++) {
                $this->shouldWriteLong($this->addressOf('_nlaJAMMAAcknowError') + $i * 0x20 + $j * 4, 0);
                $this->shouldWriteLong($this->addressOf('_nlaJAMMAStatusError') + $i * 0x20 + $j * 4, 0);
            }
        }
        for ($i = 0; $i < 31; $i++) {
            for ($j = 0; $j < 4; $j++) {
                $this->shouldWriteLong($this->addressOf('_nlaJAMMACoinOld') + $i * 0x10 + $j * 4, 0);
                $this->shouldWriteLong($this->addressOf('_nlaJAMMACoinFlg') + $i * 0x10 + $j * 4, -1);
            }
        }
        $this->shouldWriteLongTo('_nlaJAMMAPrimaryNode', 0);
        for ($i = 0; $i < 31; $i++) {
            $board = $this->addressOf('_nlaJAMMAInfo') + $i * 0xac;
            for ($j = 0; $j < 0xac; $j++) {
                $this->shouldWriteByte($board + $j, 0);
            }
            $this->shouldWriteLong($board, $i);
            $this->shouldWriteLong($this->addressOf('_nlaJAMMAAutoCommandBytes') + $i * 4, 0);
            $this->shouldWriteLong($this->addressOf('_nlaJAMMAAddCommandBytes') + $i * 4, 0);
            for ($j = 0; $j < 0x100; $j++) {
                $this->shouldWriteLong($this->addressOf('_nlaJAMMAAcknowledgeIndex') + $i * 0x400 + $j * 4, -1);
            }
        }
        for ($i = 0; $i < 31 * 0x200; $i++) {
            $this->shouldWriteByte($this->addressOf('_nlaJAMMAInput') + $i, 0);
        }
    }

    /* `fn` gets 0 or 1, then the frame's bits and the coins right after them. */
    private function shouldPassBitsAndCoins(string $fn, int $mode): void
    {
        $this->shouldCall($fn)->do(function () use ($mode) {
            if ($this->registers[4]->value !== $mode
                || $this->registers[6]->value !== $this->registers[5]->value + 4) {
                throw new \Exception("$fn arguments");
            }
        });
    }

    public function test_no_boards_falls_back(): void
    {
        $this->resolveSymbols();

        $this->call('_nlaJAMMAInit');

        $this->shouldClearEverything();
        $this->shouldCall('_nlaJAMMASearchNodes')->andReturn(0);
        $this->shouldWriteLongTo('_nlaJAMMANodes', 0);
        $this->shouldCall('_nlaInitOldJAMMA');
        $this->shouldCall('_jammaAccessWait');
        $this->shouldPassBitsAndCoins('_nlaJAMMAOldRead', 0);
    }

    public function test_identifies_and_starts_polling_the_boards(): void
    {
        $this->resolveSymbols();
        $pollLen = $this->addressOf('_nlaJAMMAAutoCommandBytes') + 1 * 4;

        $this->call('_nlaJAMMAInit');

        $this->shouldClearEverything();
        $this->shouldCall('_nlaJAMMASearchNodes')->andReturn(1);
        $this->shouldCall('_nlaJAMMASearchNodes')->andReturn(1);
        $this->shouldCall('_nlaJAMMASearchNodes')->andReturn(1);
        $this->shouldWriteLongTo('_nlaJAMMANodes', 1);
        $this->shouldCall('_nlaJAMMAFunctionCheck')->with(1)->andReturn(0);
        $this->shouldCall('_nlaJAMMAFunctionCheck')->with(1)->do(function () use ($pollLen) {
            $this->memory->writeUInt32($pollLen, U32::of(3));
        })->andReturn(1);
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAAutoCommandEntry')->with(1, 3, $this->addressOf('_nlaJAMMAAutoCommand') + 1 * 0x20);
        $this->shouldCall('_jammaAccessWait');
        $this->shouldCall('_nlaJAMMAKeepCommandHead')->with(1, 0, 0);
        $this->shouldCall('_nlaJAMMAAutoCommandHeadRequest')->with(0, 1, 0, 0);
        $this->shouldCall('_jammaAccessWait');
        $this->shouldPassBitsAndCoins('_nlaJAMMARead', 1);
        $this->shouldCall('_jammaAccessWait');
        $this->shouldPassBitsAndCoins('_nlaJAMMARead', 1);
        $this->shouldCall('_jammaAccessWait');
    }
};
