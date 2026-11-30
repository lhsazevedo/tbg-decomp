<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private int $menu;

    private function draws(int $timer, int $started, int $loadingStarted, int $status): void
    {
        foreach (['__slow_mvn', '__quick_evn_mvn', '_SpriteDraw_8c014f54', '_CabinetSetLamps_8c024560',
            '_njDrawSprite2D'] as $symbol) {
            $this->setSize($symbol, 4);
        }
        $this->setSize('_var_creditInfo_8c1d8d20', 0x6c);
        $this->menu = $this->addressOf('_var_menuState_8c1bc7a8');
        $this->initUint32($this->menu + 0x68, $timer);
        $this->initUint32($this->addressOf('_var_gameStarted_8c1d9128'), $started);
        $this->initUint32($this->addressOf('_var_loadingStarted_8c1d90a4'), $loadingStarted);
        $this->initUint32($this->addressOf('_var_creditInfo_8c1d8d20') + 0x0c, $status);

        $this->call('_TitleDrawPrompt_8c02b8d4')->with(1);

        $this->shouldCopy('__slow_mvn');
        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldCopy('__quick_evn_mvn');
        $this->shouldWriteLong($this->menu + 0x68, $timer + 1);
    }

    private function shouldCopy(string $fn): void
    {
        $this->shouldCall($fn)->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
    }

    public function test_started_shows_start(): void
    {
        $this->draws(24, 1, 0, 0);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(238.0, 197.0, -1.1, $this->menu, 17);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(288.0, 170.0, -1.1, $this->menu, 18);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(-128, 0);
    }

    public function test_hidden_once_started_on_the_loading_screen(): void
    {
        $this->draws(4, 0, 1, 2);
    }

    public function test_no_credit_blinks_sprite_3(): void
    {
        $this->draws(4, 0, 0, 0);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(240.0, 204.0, -1.1, $this->menu, 3);
    }

    public function test_status_1_draws_the_cart_texture(): void
    {
        $this->draws(4, 0, 0, 1);

        $sprite = 0xffffb0;
        $this->shouldWriteFloat($sprite + 0x00, 196.0);
        $this->shouldWriteFloat($sprite + 0x04, 204.0);
        $this->shouldWriteFloat($sprite + 0x08, 0.0);
        $this->shouldWriteFloat($sprite + 0x0c, 1.0);
        $this->shouldWriteFloat($sprite + 0x10, 1.0);
        $this->shouldWriteLong($sprite + 0x14, 0);
        $this->shouldWriteLong($sprite + 0x18, $this->addressOf('_var_promptTexture_8c1d9140') + 0x38);
        $this->shouldWriteLong($sprite + 0x1c, $sprite - 0x14);
        $this->shouldCall('_njDrawSprite2D')->with($sprite, 0, -1.1, 32);
    }

    public function test_credit_shows_start_and_lights_the_lamp(): void
    {
        $this->draws(4, 0, 0, 2);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(238.0, 197.0, -1.1, $this->menu, 17);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(288.0, 170.0, -1.1, $this->menu, 18);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(-128, 0);
    }

    public function test_credit_turns_the_lamp_off_while_blinking_off(): void
    {
        $this->draws(24, 0, 0, 2);

        $this->shouldCall('_SpriteDraw_8c014f54')->with(238.0, 197.0, -1.1, $this->menu, 17);
        $this->shouldCall('_CabinetSetLamps_8c024560')->with(127, 1);
    }

    public function test_starts_over_after_30(): void
    {
        $this->draws(30, 0, 0, 0);

        $this->shouldWriteLong($this->menu + 0x68, 0);
    }
};
