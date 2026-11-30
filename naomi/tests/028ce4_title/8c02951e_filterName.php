<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function input(array $letters): int
    {
        $input = $this->alloc(8);
        foreach ($letters as $i => $letter) {
            $this->initUint8($input + 4 + $i, $letter & 0xff);
        }
        return $input;
    }

    private function shouldReplace(int $input): void
    {
        // IMA
        $this->shouldWriteByte($input + 4, 8);
        $this->shouldWriteByte($input + 5, 12);
        $this->shouldWriteByte($input + 6, 0);
    }

    public function test_replaces_sex(): void
    {
        $input = $this->input([18, 4, 23]);

        $this->call('_filterName_8c02951e')->with($input);

        $this->shouldReplace($input);
    }

    public function test_replaces_xxx(): void
    {
        $input = $this->input([23, 23, 23]);

        $this->call('_filterName_8c02951e')->with($input);

        $this->shouldReplace($input);
    }

    public function test_replaces_xx(): void
    {
        $input = $this->input([23, 23, -1]);

        $this->call('_filterName_8c02951e')->with($input);

        $this->shouldReplace($input);
    }

    public function test_replaces_xx_29(): void
    {
        $input = $this->input([23, 23, 29]);

        $this->call('_filterName_8c02951e')->with($input);

        $this->shouldReplace($input);
    }

    public function test_replaces_x_29_x(): void
    {
        $input = $this->input([23, 29, 23]);

        $this->call('_filterName_8c02951e')->with($input);

        $this->shouldReplace($input);
    }

    public function test_keeps_se_y(): void
    {
        $input = $this->input([18, 4, 24]);

        $this->call('_filterName_8c02951e')->with($input);
    }

    public function test_keeps_s_d_x(): void
    {
        $input = $this->input([18, 3, 23]);

        $this->call('_filterName_8c02951e')->with($input);
    }

    public function test_keeps_xyx(): void
    {
        $input = $this->input([23, 24, 23]);

        $this->call('_filterName_8c02951e')->with($input);
    }

    public function test_keeps_abc(): void
    {
        $input = $this->input([0, 1, 2]);

        $this->call('_filterName_8c02951e')->with($input);
    }
};
