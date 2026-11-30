<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_clears_the_link(): void
    {
        $link = $this->addressOf('_var_motorLink_8c1742d8');

        $this->call('_motorLinkReset_8c023d42');

        $this->shouldWriteLong($link, 0);
        $this->shouldWriteLong($link + 4, 0);
        $this->shouldWriteByte($link + 8, 0);
        $this->shouldWriteByte($link + 10, 0);
    }
};
