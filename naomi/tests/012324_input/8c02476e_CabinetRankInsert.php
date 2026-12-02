<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    /** @var array<int, array{int, int, int, int, int, int, int}> rank, name x3, stage, score, time */
    private array $entries = [];

    private function entries(): int
    {
        return $this->addressOf('_var_settings_8c174164') + 0x2c + 0xa0;
    }

    private function seed(): void
    {
        $this->setSize('_nlaGetTotalTime', 4);
        $this->initUint32($this->addressOf('_var_playStart_8c174354'), 1000);
        $this->initUint32($this->addressOf('_var_tally_8c174350'), 77);
        for ($i = 0; $i < 10; $i++) {
            // 3 and 4 tie
            $k = $i === 4 ? 3 : $i;
            $this->entries[$i] = [$i + 1, 0x10 + $i, 0x20 + $i, 0x30 + $i, 20 - $k, 100 + $k, 50 + $k];
            $e = $this->entries() + $i * 0x10;
            foreach ([0, 1, 2, 3, 4] as $b) {
                $this->initUint8($e + $b, $this->entries[$i][$b]);
            }
            $this->initUint32($e + 8, $this->entries[$i][5]);
            $this->initUint32($e + 12, $this->entries[$i][6]);
        }
    }

    private function shouldCompare(int $i, int $result): void
    {
        $expected = [$this->entries[$i][4], 9, $this->entries[$i][5], 77, $this->entries[$i][6], 234];
        $this->shouldCall('_compareStage_8c0246f4')->do(function () use ($expected) {
            $keys = $this->registers[4]->value;
            foreach ($expected as $k => $value) {
                if ($this->memory->readUInt32($keys + $k * 4)->value !== $value) {
                    throw new \Exception("key $k is not $value");
                }
            }
        })->andReturn($result);
    }

    public function test_inserts_the_run_and_reranks(): void
    {
        $this->seed();

        $this->call('_CabinetRankInsert_8c02476e')->with(1, 9);

        $this->shouldCall('_nlaGetTotalTime')->andReturn(1234);
        $this->shouldCompare(0, 0);
        $this->shouldCompare(1, 0);
        $this->shouldCompare(2, 1);
        $entries = $this->entries;
        for ($j = 8; $j >= 2; $j--) {
            $dst = $this->entries() + ($j + 1) * 0x10;
            foreach ([1, 2, 3, 4] as $b) {
                $this->shouldWriteByte($dst + $b, $entries[$j][$b]);
            }
            $this->shouldWriteLong($dst + 8, $entries[$j][5]);
            $this->shouldWriteLong($dst + 12, $entries[$j][6]);
            $entries[$j + 1] = [$entries[$j + 1][0], ...array_slice($entries[$j], 1)];
        }
        $e = $this->entries() + 2 * 0x10;
        $this->shouldWriteByte($e + 4, 9);
        $this->shouldWriteLong($e + 8, 77);
        $this->shouldWriteLong($e + 12, 234);
        $entries[2] = [...array_slice($entries[2], 0, 4), 9, 77, 234];
        for ($j = 0; $j < 9; $j++) {
            $tie = array_slice($entries[$j], 4) === array_slice($entries[$j + 1], 4);
            $entries[$j + 1][0] = $tie ? $entries[$j][0] : $j + 2;
            $this->shouldWriteByte($this->entries() + ($j + 1) * 0x10, $entries[$j + 1][0]);
        }
        $this->shouldReturn(2);
    }

    public function test_a_run_ranking_nowhere_is_minus_1(): void
    {
        $this->seed();

        $this->call('_CabinetRankInsert_8c02476e')->with(1, 9);

        $this->shouldCall('_nlaGetTotalTime')->andReturn(1234);
        for ($i = 0; $i < 10; $i++) {
            $this->shouldCompare($i, 0);
        }
        $this->shouldReturn(-1 & 0xffffffff);
    }
};
