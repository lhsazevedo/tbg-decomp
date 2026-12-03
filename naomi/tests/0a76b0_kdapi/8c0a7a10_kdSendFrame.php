<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// It reads Holly's ISTERR (0xa05f6908), the gun position and the scan line,
// which sh4objtest does not map: past the gun mode's bookkeeping, untested.
return new class extends TestCase {
    public function test_not_initialized(): void
    {
        $this->initUint32($this->addressOf('_kdgInitialized'), 0);

        $this->call('_kdSendFrame');

        $this->shouldReturn(0);
    }

    public function test_hands_over_the_gun_latch(): void
    {
        $this->initUint32($this->addressOf('_kdgInitialized'), 1);
        $this->initUint32($this->addressOf('_kdgGunReqPort'), 3);
        $this->initUint32($this->addressOf('_kdgGunReadPort'), 0);
        $this->initUint32($this->addressOf('_kdgFlashFlag'), 0);

        $this->call('_kdSendFrame');

        $this->shouldWriteLong($this->addressOf('_kdgGunLatchedPort'), 2);
        $this->shouldWriteLong($this->addressOf('_kdgGunReqPort'), 0);
        $this->shouldWriteLong($this->addressOf('_kdgGunReadPort'), 0);
        $this->forceStop();
    }
};
