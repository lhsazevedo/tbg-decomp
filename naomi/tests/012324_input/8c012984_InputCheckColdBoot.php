<?php

declare(strict_types=1);

// NAOMI_CHANGE_FORTY_FIVE_IN_CABINET: "FortyFive" is game's.

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_returns_0_on_a_later_call()
    {
        $this->rellocate('_const_fortyFive_8c04ef10', $this->allocString('FortyFive'));
        $this->call('_InputCheckColdBoot_8c012984');

        $this->shouldCall('_strcmp')
            ->with($this->addressOf('_var_bootSentinel_8c157aec'), "FortyFive")
            ->andReturn(0);
        $this->shouldReturn(0);
    }

    public function test_returns_1_and_plants_the_sentinel_on_the_first_call()
    {
        $this->rellocate('_const_fortyFive_8c04ef10', $this->allocString('FortyFive'));
        $this->call('_InputCheckColdBoot_8c012984');

        $this->shouldCall('_strcmp')
            ->with($this->addressOf('_var_bootSentinel_8c157aec'), "FortyFive")
            ->andReturn(1);

        $this->shouldCall('_strcpy')
            ->with($this->addressOf('_var_bootSentinel_8c157aec'), "FortyFive");
        $this->shouldReturn(1);
    }
};
