<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_requests_course_pvr_and_bin(): void
    {
        $sheet = $this->alloc(0x0c);
        $texlist = $this->alloc(0x08);
        $texname = $this->alloc(0x0c);

        $this->call('_requestCourseSheet_8c02ae10')->with($sheet);

        $this->shouldCall('_syMalloc')->with(8)->andReturn($texlist);
        $this->shouldWriteLong($sheet + 0x04, $texlist);
        $this->shouldCall('_syMalloc')->with(12)->andReturn($texname);
        $this->shouldWriteLong($sheet + 0x08, $texname);
        $this->shouldWriteLong($texlist + 0x00, $texname);
        $this->shouldWriteLong($texlist + 0x04, 1);
        $this->shouldCall('_njSetTextureName')->with($texname, "course.pvr", 0, 0);
        $this->shouldCall('_AsqRequestTexlist_8c01181c')->with("\\SYSTEM", $texlist);
        $this->shouldCall('_AsqRequestDat_8c011182')->with("\\SYSTEM", "course.bin", $sheet);
    }
};
