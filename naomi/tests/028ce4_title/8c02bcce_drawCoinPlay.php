<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_draws_the_prompt_and_credits(): void
    {
        $this->call('_drawCoinPlay_8c02bcce')->with(1);

        $this->shouldCall('_TitleDrawPrompt_8c02b8d4')->with(1);
        $this->shouldCall('_TitleDrawCredits_8c02baec')->with(1);
    }
};
