<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_defaults_the_settings_and_rankings(): void
    {
        $this->setSize('_memset', 4);
        $this->setSize('_njMemCopy', 4);
        $global = $this->addressOf('_var_settings_8c174164');
        $settings = $this->alloc(0x174);

        $this->call('_defaultSettings_8c024a68')->with($settings);

        $this->shouldCall('_memset')->with($settings, 0, 0x174);
        $this->shouldWriteLong($global, 0x01010102);
        $this->shouldWriteLong($global + 4, 0);
        foreach ([0x1c, 0x20, 0x24] as $axis) {
            $this->shouldWriteByte($settings + $axis + 1, 0);
            $this->shouldWriteByte($settings + $axis, 0xff);
            if ($axis === 0x1c) {
                $this->shouldWriteByte($settings + $axis + 2, 127);
            }
        }
        $this->shouldWriteByte($global + 0x29, 9);
        $this->shouldWriteByte($global + 0x28, 9);
        $this->shouldWriteByte($global + 0x2a, 9);
        $this->shouldWriteLong($global + 0x16c, 1);
        $this->shouldWriteByte($global + 0x170, 15);
        $this->shouldWriteByte($global + 0x171, 1);
        $this->shouldWriteWord($global + 0x172, 3);
        $this->shouldCall('_njMemCopy')->with($settings + 0x2c, $this->addressOf('_init_defaultRanking0_8c0588c4'), 0xa0);
        $this->shouldCall('_njMemCopy')->with($settings + 0xcc, $this->addressOf('_init_defaultRanking1_8c058964'), 0xa0);
    }
};
