<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

/*
 * _BusDriveSampleGround_8c023938(void): computes 10 corner/lookahead ground-sample points
 * around the bus from its heading (probe0_0x100 vs posX_0x0f4/
 * posZ_0x0fc) and queries each through the ground-query callback stored at
 * groundProbeFn_0x2c8 (GroundQueryFindPolygon_8c020914 or a GroundProbe* variant),
 * filling the ground samples at 0x190. Also reseeds probe0_0x100 and
 * probe1_0x10c (the only two points not probed) and the heading unit vector
 * headingDirX_0x274/headingDirZ_0x278. Called once per frame while driving, by both
 * placeBus_8c023310/BusInitStart_8c023610 (023310_bus_init) and
 * BusTask_8c022bdc (022bdc).
 */
return new class extends TestCase {
    private function f32(float $value): float
    {
        return unpack('f', pack('f', $value))[1];
    }

    private function fdec(float $value): int
    {
        return unpack('L', pack('f', $value))[1];
    }

    private function resolveSymbols(): void
    {
        $this->setSize('_var_busState_8c1bb9d0', 0x3c8);
        $this->setSize('_njSqrt', 4);
        $this->setSize('_GroundQueryFindPolygon_8c020914', 4);
    }

    public function test_computes_corner_samples_from_a_straight_ahead_heading(): void
    {
        $this->resolveSymbols();

        $base = $this->addressOf('_var_busState_8c1bb9d0');
        $query = $this->addressOf('_GroundQueryFindPolygon_8c020914');

        // Straight-ahead heading: probe0_0x100 is 10 units further along +z
        // than the bus's current position, so dx=0, dz=10 -- this keeps the
        // whole computation free of irrational float roundoff.
        $this->initUint32($base + 0xf4, $this->fdec(100.0)); // posX_0x0f4
        $this->initUint32($base + 0xf8, $this->fdec(5.0));   // posY_0x0f8
        $this->initUint32($base + 0xfc, $this->fdec(200.0)); // posZ_0x0fc
        $this->initUint32($base + 0x100, $this->fdec(100.0)); // probe0_0x100.x
        $this->initUint32($base + 0x104, $this->fdec(7.0));   // probe0_0x100.y
        $this->initUint32($base + 0x108, $this->fdec(210.0)); // probe0_0x100.z

        // The probe points' y (0x118..0x184): read verbatim as each probe's y (ignored by
        // the callee, but the exact bits must still match).
        for ($i = 2; $i <= 11; $i++) {
            $this->initUint32($base + 0x100 + $i * 0xc + 4, $this->fdec(7.0));
        }

        $this->initUint32($base + 0x2c8, $query); // groundProbeFn_0x2c8

        $this->call('_BusDriveSampleGround_8c023938')->with();

        $this->shouldCall('_njSqrt')->with(100.0)->andReturn(10.0);

        // ndx=0, ndz=1 -- heading fields and probe0_0x100/probe1_0x10c.
        $this->shouldWriteFloat($base + 0x274, 0.0);   // headingDirX_0x274 = ndx
        $this->shouldWriteFloat($base + 0x278, 1.0);   // headingDirZ_0x278 = ndz
        $this->shouldWriteFloat($base + 0x230, 0.0);   // headingX_0x230 = ndx*4.9
        $this->shouldWriteFloat($base + 0x238, 4.9);   // headingZ_0x238 = ndz*4.9
        $this->shouldWriteFloat($base + 0x100, 100.0); // probe0_0x100.x
        $this->shouldWriteFloat($base + 0x108, $this->f32(200.0 + 4.9)); // probe0_0x100.z
        $this->shouldWriteFloat($base + 0x10c, 100.0); // probe1_0x10c.x
        $this->shouldWriteFloat($base + 0x114, 208.0); // probe1_0x10c.z

        // lat=1.25 (ndz*1.25), lon=0 (ndx*1.25).
        $this->shouldWriteFloat($base + 0x118, 98.75);  // probe2_0x118.x
        $this->shouldWriteFloat($base + 0x120, 200.0);  // probe2_0x118.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x190, 98.75, 7.0, 200.0);

        $this->shouldWriteFloat($base + 0x124, 101.25); // probe3_0x124.x
        $this->shouldWriteFloat($base + 0x12c, 200.0);  // probe3_0x124.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x1a0, 101.25, 7.0, 200.0);

        $this->shouldWriteFloat($base + 0x130, 98.75);  // probe4_0x130.x
        $this->shouldWriteFloat($base + 0x138, 208.0);  // probe4_0x130.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x1b0, 98.75, 7.0, 208.0);

        $this->shouldWriteFloat($base + 0x13c, 101.25); // probe5_0x13c.x
        $this->shouldWriteFloat($base + 0x144, 200.0);  // probe5_0x13c.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x1c0, 101.25, 7.0, 200.0);

        $this->shouldWriteFloat($base + 0x178, 98.75);  // probe10_0x178.x
        $this->shouldWriteFloat($base + 0x180, 208.0);  // probe10_0x178.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x210, 98.75, 7.0, 208.0);

        $this->shouldWriteFloat($base + 0x184, 101.25); // probe11_0x184.x
        $this->shouldWriteFloat($base + 0x18c, 208.0);  // probe11_0x184.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x220, 101.25, 7.0, 208.0);

        $baseZ = $this->f32(200.0 - $this->f32(1.0 * 2.6));

        $this->shouldWriteFloat($base + 0x148, 98.75);  // probe6_0x148.x
        $this->shouldWriteFloat($base + 0x150, $baseZ); // probe6_0x148.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x1d0, 98.75, 5.0, $baseZ);

        $this->shouldWriteFloat($base + 0x154, 101.25); // probe7_0x154.x
        $this->shouldWriteFloat($base + 0x15c, $baseZ); // probe7_0x154.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x1e0, 101.25, 5.0, $baseZ);

        // lat/=2 -> 0.625, lon/=2 -> 0.
        $this->shouldWriteFloat($base + 0x160, 99.375);  // probe8_0x160.x
        $this->shouldWriteFloat($base + 0x168, $baseZ);  // probe8_0x160.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x1f0, 99.375, 7.0, $baseZ);

        $this->shouldWriteFloat($base + 0x16c, 100.625); // probe9_0x16c.x
        $this->shouldWriteFloat($base + 0x174, $baseZ);  // probe9_0x16c.z
        $this->shouldCall('_GroundQueryFindPolygon_8c020914')->with($base + 0x200, 100.625, 7.0, $baseZ);
    }
};
