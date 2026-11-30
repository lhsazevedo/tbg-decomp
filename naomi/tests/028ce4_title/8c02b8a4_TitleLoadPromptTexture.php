<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_loads_the_carts_file_15(): void
    {
        $tex = $this->addressOf('_var_promptTexture_8c1d9140');
        $data = $this->addressOf('_var_promptTexData_8c1d9180');
        $this->initUint32($data, 0x0c0ffee0);

        $this->call('_TitleLoadPromptTexture_8c02b8a4');

        $this->shouldWriteLong($tex + 0x38, $tex + 0x2c);
        $this->shouldWriteLong($tex + 0x3c, 1);
        $this->shouldCall('_CabinetClearMacFiles_8c0240c8');
        $this->shouldCall('_CabinetQueueMacFile_8c0240a0')->with(15, $data);
        $this->shouldCall('_CabinetLoadMacFiles_8c024012');
        $this->shouldCall('_CabinetLoadTexture_8c023fd4')->with(0x0c0ffee0, $tex, 0x30d4b);
    }
};
