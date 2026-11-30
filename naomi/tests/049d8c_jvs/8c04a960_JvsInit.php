<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;
use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function resolveSymbols(): void
    {
        foreach (['_FUN_8c0492be', '_FUN_8c049326', '_FUN_8c04b554', '_FUN_8c04b798'] as $fn) {
            $this->setSize($fn, 4);
        }
    }

    private function shouldClearEverything(): void
    {
        $this->shouldWriteLongTo('_var_newCoins_8c2620fc', 0);
        $this->shouldWriteLongTo('_var_badReplies_8c2604dc', 0);
        $this->shouldWriteLongTo('_var_parseErrors_8c2604e0', 0);
        for ($i = 0; $i < 31; $i++) {
            for ($j = 0; $j < 8; $j++) {
                $this->shouldWriteLong($this->addressOf('_var_statusErrors_8c2604e4') + $i * 0x20 + $j * 4, 0);
                $this->shouldWriteLong($this->addressOf('_var_reportErrors_8c2608c4') + $i * 0x20 + $j * 4, 0);
            }
        }
        for ($i = 0; $i < 31; $i++) {
            for ($j = 0; $j < 4; $j++) {
                $this->shouldWriteLong($this->addressOf('_var_coinCounts_8c261d1c') + $i * 0x10 + $j * 4, 0);
                $this->shouldWriteLong($this->addressOf('_var_coinResetting_8c261f0c') + $i * 0x10 + $j * 4, -1);
            }
        }
        $this->shouldWriteLongTo('_var_pollBoard_8c253604', 0);
        for ($i = 0; $i < 31; $i++) {
            $board = $this->addressOf('_var_boards_8c253608') + $i * 0xac;
            for ($j = 0; $j < 0xac; $j++) {
                $this->shouldWriteByte($board + $j, 0);
            }
            $this->shouldWriteLong($board, $i);
            $this->shouldWriteLong($this->addressOf('_var_pollCmdsLen_8c260ca4') + $i * 4, 0);
            $this->shouldWriteLong($this->addressOf('_var_queuedLen_8c261100') + $i * 4, 0);
            for ($j = 0; $j < 0x100; $j++) {
                $this->shouldWriteLong($this->addressOf('_var_replyOffsets_8c2588dc') + $i * 0x400 + $j * 4, -1);
            }
        }
        for ($i = 0; $i < 31 * 0x200; $i++) {
            $this->shouldWriteByte($this->addressOf('_var_replies_8c254adc') + $i, 0);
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

        $this->call('_JvsInit_8c04a960');

        $this->shouldClearEverything();
        $this->shouldCall('_assignAddresses_8c04a534')->andReturn(0);
        $this->shouldWriteLongTo('_var_boardCount_8c253600', 0);
        $this->shouldCall('_FUN_8c04b798');
        $this->shouldCall('_waitTwoVSyncs_8c04a50a');
        $this->shouldPassBitsAndCoins('_FUN_8c04b554', 0);
    }

    public function test_identifies_and_starts_polling_the_boards(): void
    {
        $this->resolveSymbols();
        $pollLen = $this->addressOf('_var_pollCmdsLen_8c260ca4') + 1 * 4;

        $this->call('_JvsInit_8c04a960');

        $this->shouldClearEverything();
        $this->shouldCall('_assignAddresses_8c04a534')->andReturn(1);
        $this->shouldCall('_assignAddresses_8c04a534')->andReturn(1);
        $this->shouldCall('_assignAddresses_8c04a534')->andReturn(1);
        $this->shouldWriteLongTo('_var_boardCount_8c253600', 1);
        $this->shouldCall('_identifyBoard_8c04a608')->with(1)->andReturn(0);
        $this->shouldCall('_identifyBoard_8c04a608')->with(1)->do(function () use ($pollLen) {
            $this->memory->writeUInt32($pollLen, U32::of(3));
        })->andReturn(1);
        $this->shouldCall('_waitTwoVSyncs_8c04a50a');
        $this->shouldCall('_FUN_8c0492be')->with(1, 3, $this->addressOf('_var_pollCmds_8c260d20') + 1 * 0x20);
        $this->shouldCall('_waitTwoVSyncs_8c04a50a');
        $this->shouldCall('_recordSent_8c049e52')->with(1, 0, 0);
        $this->shouldCall('_FUN_8c049326')->with(0, 1, 0, 0);
        $this->shouldCall('_waitTwoVSyncs_8c04a50a');
        $this->shouldPassBitsAndCoins('_JvsPollSync_8c04a27a', 1);
        $this->shouldCall('_waitTwoVSyncs_8c04a50a');
        $this->shouldPassBitsAndCoins('_JvsPollSync_8c04a27a', 1);
        $this->shouldCall('_waitTwoVSyncs_8c04a50a');
    }
};
