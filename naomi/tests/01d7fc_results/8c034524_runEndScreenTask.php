<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_ARCADE_RUN_END_SCREEN: the phase picks the action.
return new class extends TestCase {
    public function test_phase_0_holds(): void
    {
        $this->runPhase(0, '_runEndScreenHold_8c0344f2');
    }

    public function test_phase_1_exits(): void
    {
        $this->runPhase(1, '_runEndScreenExit_8c0344ba');
    }

    private function runPhase(int $phase, string $action): void
    {
        $this->initUint32($this->addressOf('_var_runEndScreen_8c242d6c'), $phase);
        $task = $this->alloc(0x20);
        $state = $this->alloc(4);

        $this->call('_runEndScreenTask_8c034524')->with($task, $state);

        $this->shouldCall($action)->with($task, $state);
    }
};
