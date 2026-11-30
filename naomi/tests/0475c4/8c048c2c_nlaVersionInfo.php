<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_nlam_version(): void
    {
        $this->call('_nlaVersionInfo');
        $this->shouldReturn(1.23284);
    }
};
