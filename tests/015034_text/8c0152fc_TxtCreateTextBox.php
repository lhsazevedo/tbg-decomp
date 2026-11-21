<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    public function test_allocates_and_initialises_a_box()
    {
        $this->createBox(0x240, 0x40);
    }

    public function test_divides_height_after_multiplying()
    {
        // Height not a multiple of GLYPH_HEIGHT: the original sizes the token
        // buffer as width / 24 * height / 32 (2 * 48 / 32 = 3, not 2 * 1) and
        // the line offsets as height * 4 / 32 (6 bytes, not 4).
        $this->createBox(0x30, 0x30);
    }

    private function createBox(int $width, int $height): void
    {
        $this->resolveSymbols();

        $maxChars = intdiv(intdiv($width, 24) * $height, 32) + 0x28;

        $box = $this->alloc(0x3c);
        $glyphIndexes = $this->alloc($maxChars * 2);
        $this->shouldCall('_syMalloc')->with(0x3c)->andReturn($box);

        $this->shouldWriteLong($box + 0x00, 0x20);
        $this->shouldWriteLong($box + 0x04, 0x178);
        $this->shouldWriteFloat($box + 0x08, -2.0);
        $this->shouldWriteLong($box + 0x0c, $width);
        $this->shouldWriteLong($box + 0x10, $height);
        $this->shouldWriteLong($box + 0x14, 42);
        $this->shouldWriteLong($box + 0x18, 69);
        $this->shouldWriteWord($box + 0x24, 0x0000);
        $this->shouldWriteWord($box + 0x26, 0xa94a);
        $this->shouldWriteWord($box + 0x28, 0xbdef);
        $this->shouldWriteWord($box + 0x2a, 0xc631);

        // Both divisions (by 24 and by 32) are __divls calls.
        $this->shouldCall('__divls');
        $this->shouldCall('__divls');
        $this->shouldCall('_syMalloc')->with($maxChars * 2)->andReturn($glyphIndexes);
        $this->shouldWriteLong($box + 0x2c, $glyphIndexes);
        $this->shouldCall('_syMalloc')->with(intdiv($height * 4, 32))->andReturn(0xbebacafe);
        $this->shouldWriteLong($box + 0x34, 0xbebacafe);
        $this->shouldWriteLong($box + 0x30, -1);

        // The loop bound is recomputed on every check, including the last.
        for ($i = 0; $i < $maxChars; $i++) {
            $this->shouldCall('__divls');
            $this->shouldCall('__divls');
            $this->shouldWriteWord($glyphIndexes + $i * 2, 0xffff);
        }
        $this->shouldCall('__divls');
        $this->shouldCall('__divls');

        $this->shouldWriteLong($box + 0x38, 0);

        // Note: The game passes 0 instead of 42 and 69.
        $this->singleCall('_TxtCreateTextBox_8c0152fc')
            ->with(0x20, 0x178, -2.0, $width, $height, 42, 69, -1)
            ->singleShouldReturn($box)
            ->run();
    }

    protected function resolveSymbols(): void
    {
        //$this->setSize('_var_fontResourceGroup_8c1bc794', 8);
        // Functions
        $this->setSize('_syMalloc', 4);
        $this->setSize('__divls', 4);

        $this->onCall('__divls', function () {
            $this->setRegister(0, $this->getRegister(1)->div($this->getRegister(0)));
        });
    }

    protected function isAsmObject(): bool
    {
        return str_contains($this->objectFile, '/asm/');
    }

    protected function initUint16Array(int $address, array $values): void
    {
        foreach ($values as $i => $value) {
            $this->initUint16($address + $i * 2, $value);
        }
    }
};
