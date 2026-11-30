<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function draws(int $timer): int
    {
        foreach (['__quick_evn_mvn', '_njPrintColor', '_njPrint', '_SpriteDraw_8c014f54',
            '_CabinetSetLamps_8c024560'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($menu + 0x68, $timer);

        $this->call('_drawFreePlay_8c02bbfc')->with(1);

        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
        $this->shouldCall('_njPrintColor')->with(0xff808000);
        $this->shouldCall('_njPrint')->with((30 << 16) | 28);
        $this->shouldCall('_njPrintColor')->with(0xffffffff);
        return $menu;
    }

    public function test_shows_start_while_blinking_on(): void
    {
        $menu = $this->draws(4);

        $this->shouldWriteLong($menu + 0x68, 5);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(288.0, 170.0, -1.1, $menu, 18);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(-128, 0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(238.0, 197.0, -1.1, $menu, 17);
    }

    public function test_turns_the_lamp_off_while_blinking_off(): void
    {
        $menu = $this->draws(24);

        $this->shouldWriteLong($menu + 0x68, 25);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(127, 1);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(238.0, 197.0, -1.1, $menu, 17);
    }

    public function test_starts_over_after_30(): void
    {
        $menu = $this->draws(29);

        $this->shouldWriteLong($menu + 0x68, 30);
        $this->shouldWriteLong($menu + 0x68, 0);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(-128, 0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(238.0, 197.0, -1.1, $menu, 17);
    }
};
