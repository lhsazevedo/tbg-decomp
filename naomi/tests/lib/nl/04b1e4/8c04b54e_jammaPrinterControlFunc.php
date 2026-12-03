<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_passes_the_cursor_on(): void
    {
        $cursor = $this->alloc(0x10);

        $this->call('_jammaPrinterControlFunc')->with($cursor);

        $this->shouldCall('_jammaAnyReqReportOnlyAckFunc')->with($cursor)->andReturn(2);
        $this->shouldReturn(2);
    }
};
