<?php declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

// This testcase was copied from the 8c017718_StoryMenuTask.php,
// so there could be some leftover comments from it.
return new Class extends TestCase {
    public function test_init_state_waits_for_pvm_load()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 0);

        $this->call('_freeRunMenuTask_8c017ada');

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(1);
    }

    public function test_init_state_advances()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 0);

        $this->call('_freeRunMenuTask_8c017ada');

        $this->shouldCall('_RouteGetLatch_8c01432a')->andReturn(0);
        $this->shouldCall('_AsqFreeQueues_8c011f7e');
        $this->shouldWriteLong($this->addressOf('_var_menuState_8c1bc7a8') + 0x18, 1);
        $this->shouldCall('_SndStopBgm_8c010d8a');
        $this->shouldCall('_SndPlayAdx_8c010cd6')->with(0, 15);
        $this->shouldCall('_RenderStartFadeIn_8c022a9c')->with(10);
    }

    public function test_fade_in_state_waits_for_fade()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 1);
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $this->call('_freeRunMenuTask_8c017ada');

        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1,
        );
    }

    public function test_fade_in_state_advances()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 1);
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);
        $this->initUint32($this->addressOf('_var_dialogQueue_8c225fbc') + 4 * 0, 32);

        $this->call('_freeRunMenuTask_8c017ada');

        $this->shouldCall('_CourseMenuInstallDialog_8c0170c6')->with(32);
        $this->shouldWriteLong($this->addressOf('_var_menuState_8c1bc7a8') + 0x18, 2);

        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1,
        );
    }

    public function test_dialog_state_waits_while_dialog_running()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 2);
        $this->initMenuStateUint32(0x60, 42);

        // Dialog is still running => should just break (no state advance, no new dialog)
        $this->initUint32($this->addressOf('_var_instructorDialogActive_8c225fb4'), 1);

        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $this->call('_freeRunMenuTask_8c017ada');

        // End-of-frame rendering should always run
        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1,
        );
    }

    public function test_dialog_state_pushes_next_sequence_when_there_is_more()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 2);
        $this->initMenuStateUint32(0x60, 42);

        $this->initUint32($this->addressOf('_var_instructorDialogActive_8c225fb4'), 0);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        // Dialog queue:
        // current != INSTR_COURSE_UNLOCKED to avoid unlock branch,
        // next != -1 to indicate there's more dialogs,
        // next also != INSTR_COURSE_UNLOCKED so no midiReset call.
        $seqBase = $this->addressOf('_var_dialogQueue_8c225fbc');
        $this->initUint32($seqBase + 0, 0x05); // current
        $this->initUint32($seqBase + 4, 0x22); // next (installed)

        $task = $this->alloc(0x10);
        $this->initUint32($task + 0x08, 0);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        // Effects (no course-unlock branch, just advance + install next)
        $this->shouldWriteLong($task + 0x08, 1);                // ++field_0x08
        $this->shouldCall('_CourseMenuInstallDialog_8c0170c6')->with(0x22, 0); // start next sequence

        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1
        );
    }

    public function test_dialog_state_advances_after_last_dialog()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 2);
        $this->initMenuStateUint32(0x60, 42);

        $this->initUint32($this->addressOf('_var_instructorDialogActive_8c225fb4'), 0);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        // Dialog queue:
        // current == 0x22,
        // next == -1 to indicate there's more dialogs,
        $seqBase = $this->addressOf('_var_dialogQueue_8c225fbc');
        $this->initUint32($seqBase + 0, 0x22); // current
        $this->initUint32($seqBase + 4, -1); // next

        $task = $this->alloc(0x10);
        $this->initUint32($task + 0x08, 0);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        // Effects
        $this->shouldWriteLong($task + 0x08, 1); // ++field_0x08
        $this->shouldWriteLong($this->addressOf('_var_menuState_8c1bc7a8') + 0x18, 3);
        $this->shouldCall('_MessageBoxSetText_8c02aefc')
            ->with("");

        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1
        );
    }

    /* Unlike storyMenuTask, a COURSE_UNLOCKED entry gets no unlock handling here. */
    public function test_dialog_state_ignores_course_unlocked_entry()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 2);
        $this->initMenuStateUint32(0x60, 42);

        $this->initUint32($this->addressOf('_var_instructorDialogActive_8c225fb4'), 0);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $seqBase = $this->addressOf('_var_dialogQueue_8c225fbc');
        $this->initUint32($seqBase + 0, 13); // INSTR_COURSE_UNLOCKED
        $this->initUint32($seqBase + 4, -1);

        $task = $this->alloc(0x10);
        $this->initUint32($task + 0x08, 0);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        $this->shouldWriteLong($task + 0x08, 1);
        $this->shouldWriteLong($this->addressOf('_var_menuState_8c1bc7a8') + 0x18, 3);
        $this->shouldCall('_MessageBoxSetText_8c02aefc')
            ->with("");

        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1
        );
    }

    public function test_idle_state_handles_cursor_and_renders_frame()
    {
        $this->resolveSymbols();
        $this->initMenuStateUint32(0x18, 3);
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $task = $this->alloc(0x10);
        $this->initUint32($task + 0x08, 0);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        $this->shouldCall('_handleCourseMenuInput_8c017126');
        $this->shouldRenderFrame(spriteNo: 42, textboxIndex: 21, menuTextboxReturns: 1);
    }

    public function test_animating_state_waits_until_interpolation_finishes()
    {
        $this->resolveSymbols();

        // Enter ANIMATING state
        $this->initMenuStateUint32(0x18, 4);
        // ResourceGroupB sprite index + textbox index for epilogue
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        // Allocate task (unused by this branch)
        $task = $this->alloc(0x10);

        // Invoke
        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        // ANIMATING branch: interpolate returns false -> remain in state 4
        $this->shouldCall('_CourseMenuInterpolateCursor_8c016d2c')->andReturn(0);

        // Epilogue rendering
        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1
        );
    }

    public function test_animating_state_advances_to_idle_when_interpolation_finishes()
    {
        $this->resolveSymbols();

        // Enter ANIMATING state
        $this->initMenuStateUint32(0x18, 4);
        // ResourceGroupB sprite index + textbox index for epilogue
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        // Allocate task (unused by this branch)
        $task = $this->alloc(0x10);

        // Invoke
        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        // ANIMATING branch: interpolate returns true -> write state = IDLE (3)
        $this->shouldCall('_CourseMenuInterpolateCursor_8c016d2c')->andReturn(1);
        $this->shouldWriteLong($this->addressOf('_var_menuState_8c1bc7a8') + 0x18, 3);

        // Epilogue rendering
        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1
        );
    }

    public function test_course_selected_state_increments_timer_and_waits_until_threshold()
    {
        $this->resolveSymbols();

        // Enter COURSE_SELECTED state
        $this->initMenuStateUint32(0x18, 5);
        // 8 -> 9 (still <= 10, so no fade)
        $this->initMenuStateUint32(0x68, 8);

        // Epilogue inputs
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $task = $this->alloc(0x10);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        $base = $this->addressOf('_var_menuState_8c1bc7a8');

        // timer++
        $this->shouldWriteLong($base + 0x68, 9);
        // shared epilogue: cursorVisible_0x48 = (timer_0x68 & 1) -> 9 & 1 = 1
        $this->shouldWriteLong($base + 0x48, 1);

        $this->shouldRenderFrame(42, 21, 1);
    }

    public function test_course_selected_state_advances_to_fade_out_after_threshold()
    {
        $this->resolveSymbols();

        // Enter COURSE_SELECTED state
        $this->initMenuStateUint32(0x18, 5);
        // 10 -> 11 (> 10) triggers fade out
        $this->initMenuStateUint32(0x68, 10);

        // Epilogue inputs
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $task = $this->alloc(0x10);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        $base = $this->addressOf('_var_menuState_8c1bc7a8');

        // timer++
        $this->shouldWriteLong($base + 0x68, 11);
        $this->shouldWriteLong($base + 0x18, 6);
        // state -> FADE_OUT and fadeout(10)
        $this->shouldCall('_RenderStartFadeOut_8c022b60')->with(10);

        $this->shouldWriteLong($base + 0x48, 1);
        $this->shouldRenderFrame(42, 21, 1);
    }

    public function test_fade_out_state_waits_for_fade()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 6);
        $this->initMenuStateUint32(0x68, 7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1);
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $this->call('_freeRunMenuTask_8c017ada');

        $this->shouldWriteLong($this->addressOf('_var_menuState_8c1bc7a8') + 0x68, 8);
        $this->shouldWriteLong($this->addressOf('_var_menuState_8c1bc7a8') + 0x48, 0);
        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1,
        );
    }

    public function test_fade_out_state_waits_for_init_adxPlaying_8c03bd80()
    {
        $this->resolveSymbols();

        $this->initMenuStateUint32(0x18, 6);
        $this->initMenuStateUint32(0x68, 7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), 1);

        $this->call('_freeRunMenuTask_8c017ada');
    }

    public function test_fade_out_state_happy_path_without_free()
    {
        $this->resolveSymbols();

        // Enter FADE_OUT
        $this->initMenuStateUint32(0x18, 6);
        // No fade in progress, init flag cleared
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), 0);

        // Choose coordinates that DISABLE the free path: cursorCol_0x3c == 1 && cursorRow_0x40 == 0
        $this->initMenuStateUint32(0x3c, 1);
        $this->initMenuStateUint32(0x40, 0);

        // Allocate task (passed to callback)
        $task = $this->alloc(0x10);

        // Invoke frame
        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        $base = $this->addressOf('_var_menuState_8c1bc7a8');

        // No freeResourceGroup path here

        // selected = 0
        $this->shouldWriteLong($base + 0x38, 0);

        // field_0x50 <- btn[idx].field_0x18
        $this->shouldWriteLong($base + 0x50, 0);

        $this->shouldCall('_SystemMenuEnter_8c01ba64')->with($task);
    }

    public function test_fade_out_state_happy_path_with_free()
    {
        $this->resolveSymbols();

        // Enter FADE_OUT and ensure we're allowed to proceed
        $this->initMenuStateUint32(0x18, 6);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0);
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), 0);

        // Coordinates that TRIGGER the free path: cursorCol_0x3c != 1 (e.g., 2) || cursorRow_0x40 != 0
        $this->initMenuStateUint32(0x3c, 2);
        $this->initMenuStateUint32(0x40, 0);

        // Allocate task (passed to callback)
        $task = $this->alloc(0x10);

        // Invoke
        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        $base = $this->addressOf('_var_menuState_8c1bc7a8');

        // Conditional free branch
        $this->shouldCall('_CourseMenuFreeResourceGroup_8c0185c4')->with($base + 0x0c);
        $this->shouldWriteLong($this->addressOf('_var_currentSysResGroupInfo_8c225fb0'), -1);

        // selected = 0
        $this->shouldWriteLong($base + 0x38, 0);

        // field_0x50 <- btn[idx].field_0x18
        $this->shouldWriteLong($base + 0x50, 0);

        // Indirect callback invoked with task
        $this->shouldCall('_courseMenuConfirmInit_8c0184cc')->with($task);
    }

    public function test_fade_out_to_main_menu_waits_while_fading()
    {
        $this->resolveSymbols();

        // Enter FADE_OUT_TO_MAIN_MENU
        $this->initMenuStateUint32(0x18, 7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 1); // still fading -> break

        // Epilogue inputs
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $task = $this->alloc(0x10);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        // No state writes or menu switch while fading; epilogue rendering runs
        $this->shouldRenderFrame(
            spriteNo: 42,
            textboxIndex: 21,
            menuTextboxReturns: 1
        );
    }

    public function test_fade_out_to_main_menu_waits_for_init_adxPlaying_8c03bd80()
    {
        $this->resolveSymbols();

        // Enter FADE_OUT_TO_MAIN_MENU
        $this->initMenuStateUint32(0x18, 7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0); // fade done
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), 1);

        // Epilogue inputs
        $this->initMenuStateUint32(0x60, 42);
        $this->initUint32($this->addressOf('_var_menuTextboxCharLimit_8c225fb8'), 21);

        $task = $this->alloc(0x10);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);
    }

    public function test_fade_out_to_main_menu()
    {
        $this->resolveSymbols();

        // Enter FADE_OUT_TO_MAIN_MENU
        $this->initMenuStateUint32(0x18, 7);
        $this->initUint32($this->addressOf('_var_isFading_8c226568'), 0); // fade finished
        $this->initUint32($this->addressOf('_init_adxPlaying_8c03bd80'), 0);

        $task = $this->alloc(0x10);

        $this->call('_freeRunMenuTask_8c017ada')->with($task, 0);

        // Returns before the epilogue rendering. Unlike the story task, this
        // one leaves var_runReportPending_8c1bb8b8 alone.
        $this->shouldCall('_MainMenuEnter_8c01a09a')->with($task);
    }

    private function initMenuStateUint32($offset, $value) {
        $this->initUint32($this->addressOf('_var_menuState_8c1bc7a8') + $offset, $value);
    }

    private function resolveSymbols(): void
    {
        $this->setSize('_var_menuState_8c1bc7a8', 0x6c);
        $this->setSize('_init_adxPlaying_8c03bd80', 4);
        $this->setSize('_var_isFading_8c226568', 4);
        $this->setSize('_var_progress_8c1ba1cc', 0x94);
        // menu-entry onSelect callback into the Save unit (address taken in a table)
        $this->setSize('_SystemMenuEnter_8c01ba64', 4);
    }

    /**
     * Seed 9 course button values in var_progress_8c1ba1cc.courses_0x44.
     * Values will be base, base+1, c base+8.
     */
    private function seedCourseButtonValues(int $baseVal): void
    {
        $src = $this->addressOf('_var_progress_8c1ba1cc') + 0x44;
        for ($i = 0; $i < 9; $i++) {
            $this->initUint8($src + $i * 8, $baseVal + $i);
        }
    }

    /**
     * Assert that init_courseMenuButtons[2..4,7..9,12..14].field_0x04
     * got written with base, base+1, c base+8.
     */
    private function shouldWriteCourseButtonValues(int $baseVal): void
    {
        $btnBase = $this->addressOf('_init_courseMenuButtons_8c04442c');
        $indices = [2, 3, 4, 7, 8, 9, 12, 13, 14];

        foreach ($indices as $i => $idx) {
            $this->shouldWriteLong($btnBase + $idx * 0x1c + 0x04, $baseVal + $i);
        }
    }

    private function shouldRenderFrame(int $spriteNo, int $textboxIndex, int $menuTextboxReturns = 1): void
    {
        // $this->shouldCall('_CourseMenuDrawDateAndExp_8c016ee6');
        $this->shouldCall('_drawCourseButtons_8c017590');
        $this->shouldDrawSprite(0x0c, 0x09, 0.0, 0.0, -5.0);
        // $this->shouldDrawSprite(0x00, 0x2b, 0.0, 0.0, -4.0);
        $this->shouldCall('_MessageBoxDrawText_8c02af1c')->with($textboxIndex)->andReturn($menuTextboxReturns);
        if ($menuTextboxReturns) {
            $this->shouldDrawSprite(0x00, 1, 0.0, 0.0, -5.0);
        }
        $this->shouldDrawSprite(0x0c, $spriteNo, 0.0, 0.0, -6.0);
        $this->shouldDrawSprite(0x00, 0x00, 0.0, 0.0, -7.0);
        $this->shouldCall('_AsqGetRandomA_8c012166');
    }

    private function shouldDrawSprite(
        int $resourceGroup,
        int $spriteNo,
        float $x,
        float $y,
        float $priority,
    ) {
        $this->shouldCall('_SpriteDraw_8c014f54')->with(
            $this->addressOf('_var_menuState_8c1bc7a8') + $resourceGroup,
            $spriteNo,
            $x,
            $y,
            $priority,
        );
    }
};
