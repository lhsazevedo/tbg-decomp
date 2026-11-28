<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// NAOMI_CHANGE_HUD_OVERLAY: backdrop i is one of two translucent octagons.
return new class extends TestCase {
    private function draw(int $i, string $table): void
    {
        $this->call('_drawOverlayBackdrop_8c03681e')->with($i);

        $this->shouldCall('__quick_evn_mvn')->do(function ($params) {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            $len = $this->registers[0]->value;
            for ($k = 0; $k < $len; $k++) {
                $this->memory->writeUInt8($dst + $k, $this->readUInt8($src + $k));
            }
        });
        $this->shouldCall('_njDrawPolygon')->with($this->addressOf($table), 8, 1);
    }

    public function test_backdrop_0(): void
    {
        $this->draw(0, '_init_overlayBackdrop0_8c063388');
    }

    public function test_backdrop_1(): void
    {
        $this->draw(1, '_init_overlayBackdrop1_8c063408');
    }
};
