<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function f32(float $value): float
    {
        return unpack('f', pack('f', $value))[1];
    }

    private function initFloat(int $address, float $value): void
    {
        $raw = unpack('L', pack('f', $value))[1];
        $this->initUint32($address, $raw);
    }

    private function knockBack(float $frameSpeed, int $cooldown, int $vib): int
    {
        $this->setSize('_BusDriveEnterKnockback_8c023bce', 4);
        $this->setSize('_VibStart_8c010f7a', 4);
        $this->setSize('_var_playerBus_8c1bbd9c', 4);

        $me = $this->alloc(0x2b8);
        $this->initUint32($this->addressOf('_var_playerBus_8c1bbd9c'), $me);

        $other = $this->alloc(0x2b8);
        $this->initFloat($other + 0x29c, 0.6); // dirX
        $this->initFloat($other + 0x2a0, 0.8); // dirZ
        $this->initUint32($this->addressOf('_var_hitVehicle_8c228668'), $other);

        $this->initFloat($this->addressOf('_var_bumpSpeed_8c228670'), 2.5);
        $this->initFloat($this->addressOf('_var_frameSpeed_8c22866c'), $frameSpeed);
        $this->initUint32($this->addressOf('_var_cooldownCollision_8c228690'), $cooldown);

        $this->call('_knockBackPlayer_8c02b5d0');

        $this->shouldCall('_BusDriveEnterKnockback_8c023bce');
        $this->shouldWriteFloat($me + 0x27c, $this->f32($this->f32(2.5) + $this->f32(0.3))); // var_bumpSpeed_8c228670 + 0.3
        $this->shouldWriteFloat($me + 0x29c, -$this->f32(0.6));
        $this->shouldWriteFloat($me + 0x2a0, -$this->f32(0.8));
        $this->shouldWriteFloat($me + 0x2ac, -$this->f32(0.6));
        $this->shouldWriteFloat($me + 0x2b0, -$this->f32(0.8));
        $this->shouldCall('_VibStart_8c010f7a')->with($vib);

        return $me;
    }

    public function test_low_speed_bump_applies_low_tier_penalty(): void
    {
        $this->knockBack(0.05, 0xfffffffb, 4); // -5: cooldown expired
        $this->shouldCall('_adjustPoints_8c02b464')->with(1, 0xffffffe2); // -30
        $this->shouldCall('_armCooldowns_8c02b578')->with(1);
    }

    public function test_mid_speed_bump_applies_mid_tier_penalty(): void
    {
        $this->knockBack(0.2, 0xffffffff, 5); // -1: cooldown expired
        $this->shouldCall('_adjustPoints_8c02b464')->with(2, 0xffffffc4); // -60
        $this->shouldCall('_armCooldowns_8c02b578')->with(1);
    }

    public function test_high_speed_bump_applies_high_tier_penalty(): void
    {
        $this->knockBack(0.5, 0xffffffff, 6);
        $this->shouldCall('_adjustPoints_8c02b464')->with(0, 0xffffff38); // -200
        $this->shouldCall('_armCooldowns_8c02b578')->with(1);
    }

    public function test_active_cooldown_skips_penalty(): void
    {
        $this->knockBack(0.5, 0, 6);
    }
};
