<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_the_test_mode(): void
    {
        $this->call('_nlaExitTestMode');
        $this->shouldWriteLong($this->addressOf('_nlaTestMode'), 0);
    }
};
