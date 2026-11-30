<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_on_sets_0x1000(): void
    {
        $this->call('_nlaPFSBAccessBank')->with(1);

        $this->shouldWriteLong($this->addressOf('_nlaPFSBBank'), 0x1000);
    }

    public function test_off_clears_it(): void
    {
        $this->call('_nlaPFSBAccessBank')->with(0);

        $this->shouldWriteLong($this->addressOf('_nlaPFSBBank'), 0);
    }
};
