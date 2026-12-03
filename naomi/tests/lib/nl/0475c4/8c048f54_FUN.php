<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_installs_the_maple_handler(): void
    {
        $this->setSize('_njWaitVSync', 4);
        $this->setSize('_kdSetHandler', 4);

        $this->call('_FUN_8c048f54');
        $this->shouldCall('_njWaitVSync');
        $this->shouldWriteLong($this->addressOf('_var_8c253450'), 0);
        $this->shouldCall('_kdSetHandler')->with(31, $this->addressOf('_FUN_8c048996'));
        $this->shouldCall('_njWaitVSync');
    }
};
