<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    /* the reader's coins pointer, for the count */
    private \ArrayObject $coins;

    private function resolveSymbols(int $mode, int $disabled): void
    {
        $this->coins = new \ArrayObject();
        foreach (['_var_boardCount_8c253600', '_var_pollBoard_8c253604', '_var_8c252670', '_var_newCoins_8c2620fc'] as $var) {
            $this->setSize($var, 4);
        }
        foreach (['_FUN_8c04b554', '_JvsPollSync_8c04a27a', '_JvsPollDualSync_8c04a45c', '_JvsPoll_8c04a200', '_FUN_8c049ada'] as $fn) {
            $this->setSize($fn, 4);
        }
        $this->initUint32($this->addressOf('_var_boardCount_8c253600'), $mode);
        $this->initUint32($this->addressOf('_var_pollBoard_8c253604'), 7);
        $this->initUint32($this->addressOf('_var_8c252670'), $disabled);
        $this->initUint32($this->addressOf('_var_newCoins_8c2620fc'), 5);
    }

    /* The reader gets the coin bits and the (zeroed) per-chute coins. */
    private function shouldReadChutes(string $fn, int $mode): void
    {
        $bits = $this->addressOf('_var_coinBits_8c2535f4');
        $coins = $this->coins;
        $this->shouldCall($fn)->do(function () use ($mode, $bits, $coins) {
            if ($this->registers[4]->value !== $mode || $this->registers[5]->value !== $bits) {
                throw new \Exception('reader arguments');
            }
            $coins[0] = $this->registers[6]->value;
            for ($i = 0; $i < 4; $i++) {
                if ($this->memory->readUInt32($coins[0] + $i * 4)->value !== 0) {
                    throw new \Exception("coins[$i] not cleared");
                }
            }
        });
    }

    private function shouldCount(int $bits): void
    {
        $coins = $this->coins;
        $this->shouldCall('_FUN_8c049ada')->do(function () use ($bits, $coins) {
            if ($this->registers[4]->value !== $bits || $this->registers[5]->value !== $coins[0]) {
                throw new \Exception('count arguments');
            }
        })->andReturn(2);
        $this->shouldWriteLong($this->addressOf('_var_newCoins_8c2620fc'), 7);
        $this->shouldCall('_pulseCounters_8c049b7e');
    }

    public function test_mode_0(): void
    {
        $this->resolveSymbols(0, 0);
        $this->initUint32($this->addressOf('_var_coinBits_8c2535f4'), 0x13);

        $this->call('_CoinUpdate_8c049bf0');

        $this->shouldReadChutes('_FUN_8c04b554', 0);
        $this->shouldCount(0x13);
    }

    public function test_mode_1(): void
    {
        $this->resolveSymbols(1, 0);
        $this->initUint32($this->addressOf('_var_coinBits_8c2535f4'), 0x13);

        $this->call('_CoinUpdate_8c049bf0');

        $this->shouldReadChutes('_JvsPollSync_8c04a27a', 1);
        $this->shouldCount(0x13);
    }

    public function test_other_modes_pass_the_setting(): void
    {
        $this->resolveSymbols(3, 0);
        $this->initUint32($this->addressOf('_var_coinBits_8c2535f4'), 0x13);

        $this->call('_CoinUpdate_8c049bf0');

        $this->shouldReadChutes('_JvsPoll_8c04a200', 7);
        $this->shouldCount(0x13);
    }

    public function test_mode_2_reads_two_chutes(): void
    {
        $this->resolveSymbols(2, 0);
        $bits = $this->addressOf('_var_coinBits_8c2535f4');
        $bits2 = $this->addressOf('_var_coinBits2_8c2535f8');
        $this->initUint32($bits, 0x13);
        $this->initUint32($bits2, 0x31);
        $coins = $this->coins;

        $this->call('_CoinUpdate_8c049bf0');

        $this->shouldCall('_JvsPollDualSync_8c04a45c')->do(function () use ($bits, $bits2, $coins) {
            $sp = $this->registers[15]->value;
            $coins[0] = $this->registers[6]->value;
            $coins2 = $this->memory->readUInt32($sp + 4)->value;
            if ($this->registers[4]->value !== 2 || $this->registers[5]->value !== $bits
                || $this->registers[7]->value !== 1
                || $this->memory->readUInt32($sp)->value !== $bits2) {
                throw new \Exception('reader arguments');
            }
            // the second chute's coins
            $this->memory->writeBytes($coins2, pack('V', 3));
        });
        $this->shouldWriteLong($bits, 0x10);
        $this->shouldWriteLong($bits2, 0x10);
        $this->shouldWriteLong($bits, 0x30);
        $this->shouldCall('_FUN_8c049ada')->do(function () use ($coins) {
            foreach ([1 => 3, 2 => 0, 3 => 0] as $i => $v) {
                if ($this->memory->readUInt32($coins[0] + $i * 4)->value !== $v) {
                    throw new \Exception("coins[$i]");
                }
            }
            if ($this->registers[4]->value !== 0x30) {
                throw new \Exception('count bits');
            }
        })->andReturn(2);
        $this->shouldWriteLong($this->addressOf('_var_newCoins_8c2620fc'), 7);
        $this->shouldCall('_pulseCounters_8c049b7e');
    }

    public function test_disabled_reads_but_does_not_count(): void
    {
        $this->resolveSymbols(0, 1);
        $this->initUint32($this->addressOf('_var_coinBits_8c2535f4'), 0x13);

        $this->call('_CoinUpdate_8c049bf0');

        $this->shouldReadChutes('_FUN_8c04b554', 0);
    }
};
