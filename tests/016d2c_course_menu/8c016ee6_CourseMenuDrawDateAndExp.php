<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;
use Lhsazevedo\Sh4ObjTest\Simulator\Types\U32;

if (!function_exists('fdec')) {
    function fdec(float $value) {
        return unpack('L', pack('f', $value))[1];
    }
}

return new class extends TestCase {
    /* Single-digit day: number at x=84, weekday glyph 6 + index. */
    public function test_single_digit_day()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc'), 9);
        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc') + 0x90, 0xcafe0001);

        $this->call('_CourseMenuDrawDateAndExp_8c016ee6');

        $this->shouldCall('_drawInteger_8c016e6c')->with(84.0, 9, 82.0);
        $this->shouldCall('_getWeekDayIndex_8c016ed2')->andReturn(2);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            $this->addressOf('_var_menuState_8c1bc7a8'),
            8,
            112.0,
            82.0,
            -4.0,
        );
        $this->shouldCall('_drawInteger_8c016e6c')->with(
            534.0, 0xcafe0001, 82.0
        );
    }

    /* Two-digit day shifts the number to x=95. */
    public function test_two_digit_day()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc'), 10);
        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc') + 0x90, 0xcafe0001);

        $this->call('_CourseMenuDrawDateAndExp_8c016ee6');

        $this->shouldCall('_drawInteger_8c016e6c')->with(95.0, 10, 82.0);
        $this->shouldCall('_getWeekDayIndex_8c016ed2')->andReturn(4);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            $this->addressOf('_var_menuState_8c1bc7a8'),
            6 + 4,
            112.0,
            82.0,
            -4.0,
        );
        $this->shouldCall('_drawInteger_8c016e6c')->with(
            534.0, 0xcafe0001, 82.0
        );
    }

    /* Day 15 draws holiday glyph 13 instead of the weekday. */
    public function test_day_15_holiday_glyph()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc'), 15);
        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc') + 0x90, 0xcafe0001);

        $this->call('_CourseMenuDrawDateAndExp_8c016ee6');

        $this->shouldCall('_drawInteger_8c016e6c')->with(95.0, 15, 82.0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            $this->addressOf('_var_menuState_8c1bc7a8'),
            13,
            112.0,
            82.0,
            -4.0,
        );
        $this->shouldCall('_drawInteger_8c016e6c')->with(
            534.0, 0xcafe0001, 82.0
        );
    }

    /* Day 23 draws holiday glyph 14 instead of the weekday. */
    public function test_day_23_holiday_glyph()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc'), 23);
        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc') + 0x90, 0xcafe0001);

        $this->call('_CourseMenuDrawDateAndExp_8c016ee6');

        $this->shouldCall('_drawInteger_8c016e6c')->with(95.0, 23, 82.0);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            $this->addressOf('_var_menuState_8c1bc7a8'),
            14,
            112.0,
            82.0,
            -4.0,
        );
        $this->shouldCall('_drawInteger_8c016e6c')->with(
            534.0, 0xcafe0001, 82.0
        );
    }

    /* Day 24 is back to the weekday glyph. */
    public function test_day_after_holiday()
    {
        $this->resolveSymbols();

        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc'), 24);
        $this->initUint32($this->addressOf('_var_progress_8c1ba1cc') + 0x90, 0xcafe0001);

        $this->call('_CourseMenuDrawDateAndExp_8c016ee6');

        $this->shouldCall('_drawInteger_8c016e6c')->with(95.0, 24, 82.0);
        $this->shouldCall('_getWeekDayIndex_8c016ed2')->andReturn(3);
        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            $this->addressOf('_var_menuState_8c1bc7a8'),
            9,
            112.0,
            82.0,
            -4.0,
        );
        $this->shouldCall('_drawInteger_8c016e6c')->with(534.0, 0xcafe0001, 82.0);
    }

    public function resolveSymbols()
    {
        $this->setSize('_var_progress_8c1ba1cc', 0xd2);
        // Functions
        $this->setSize('__modlu', 4);
    }
};

