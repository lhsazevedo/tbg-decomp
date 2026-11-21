<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_1()
    {
        $this->initUint32($this->addressOf('_var_pvmQueue_8c157abc'), 0xbebacafe);

        $this->shouldWriteTo('_var_pvmQueueRear_8c157ac0', 0xbebacafe);
        $this->shouldWriteStringTo('_var_queueBaseDir_8c157a80', "DATA EMPTY");
        $this->shouldWriteTo('_var_pvmQueueIsIdle_8c157ac8', 1);

        $this->singleCall('_resetPvmQueue_8c011aa8')->run();
    }
};
