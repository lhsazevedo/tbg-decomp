<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private const SMSB = 0x42534d53;
    private const SMPB = 0x42504d53;
    private const SMDB = 0x42444d53;
    private const SOSB = 0x42534f53;
    private const SPSR = 0x52535053;
    private const SFPB = 0x42504653;
    private const SFOB = 0x424f4653;
    private const SFPW = 0x57504653;
    private const SDRV = 0x56524453;
    private const SMLT = 0x544c4d53;

    private int $wrk;

    private function resolveSymbols(bool $init = true): void
    {
        $this->setSize('_sdgWrkPtr', 4);
        $this->wrk = $init ? $this->alloc(0x438) : 0;
        $this->initUint32($this->addressOf('_sdgWrkPtr'), $this->wrk);
    }

    // The bank's entry in the work's table (from 0xa4) holds ptr, size
    private function readsEntry(int $type, int $bank, int $offset): void
    {
        $this->resolveSymbols();
        $this->initUint32($this->wrk + $offset, 0x1000);
        $this->initUint32($this->wrk + $offset + 4, 0x200);
        $ptr = $this->alloc(4);
        $size = $this->alloc(4);

        $this->call('_sdSndMemGetBankStat')->with($type, $bank, $ptr, $size);

        $this->shouldWriteLong($ptr, 0x1000);
        $this->shouldWriteLong($size, 0x200);
        $this->shouldReturn(0);
    }

    private function rejectsBank(int $type, int $bank): void
    {
        $this->resolveSymbols();
        $ptr = $this->alloc(4);
        $size = $this->alloc(4);

        $this->call('_sdSndMemGetBankStat')->with($type, $bank, $ptr, $size);

        $this->shouldReturn(0x09000004);
    }

    private function rejectsType(int $type): void
    {
        $this->resolveSymbols();
        $ptr = $this->alloc(4);
        $size = $this->alloc(4);

        $this->call('_sdSndMemGetBankStat')->with($type, 0, $ptr, $size);

        $this->shouldWriteLong($ptr, 0);
        $this->shouldWriteLong($size, -1);
        $this->shouldReturn(0x09000101);
    }

    public function test_fails_before_the_library_is_initialised(): void
    {
        $this->resolveSymbols(false);

        $this->call('_sdSndMemGetBankStat')->with(self::SMSB, 0, $this->alloc(4), $this->alloc(4));

        $this->shouldReturn(0x0d000001);
    }

    public function test_fails_on_a_null_ptr(): void
    {
        $this->resolveSymbols();

        $this->call('_sdSndMemGetBankStat')->with(self::SMSB, 0, 0, $this->alloc(4));

        $this->shouldReturn(0x03000001);
    }

    public function test_fails_on_a_null_size(): void
    {
        $this->resolveSymbols();

        $this->call('_sdSndMemGetBankStat')->with(self::SMSB, 0, $this->alloc(4), 0);

        $this->shouldReturn(0x03000001);
    }

    public function test_fails_on_a_negative_bank(): void
    {
        $this->rejectsBank(self::SMSB, -1);
    }

    public function test_reads_a_midi_sequence_bank(): void
    {
        $this->readsEntry(self::SMSB, 15, 0xa4 + 15 * 8);
    }

    public function test_reads_a_midi_program_bank(): void
    {
        $this->readsEntry(self::SMPB, 3, 0x124 + 3 * 8);
    }

    public function test_reads_a_midi_drum_bank(): void
    {
        $this->readsEntry(self::SMDB, 1, 0x334 + 1 * 8);
    }

    public function test_reads_a_shot_bank(): void
    {
        $this->readsEntry(self::SOSB, 2, 0x1a4 + 2 * 8);
    }

    public function test_reads_a_stream_ring_buffer(): void
    {
        $this->readsEntry(self::SPSR, 4, 0x224 + 4 * 8);
    }

    public function test_reads_the_fx_program_bank(): void
    {
        $this->readsEntry(self::SFPB, 0, 0x2a4);
    }

    public function test_reads_the_fx_output_bank(): void
    {
        $this->readsEntry(self::SFOB, 0, 0x324);
    }

    public function test_reads_the_fx_program_work(): void
    {
        $this->readsEntry(self::SFPW, 0, 0x32c);
    }

    public function test_rejects_midi_sequence_bank_16(): void
    {
        $this->rejectsBank(self::SMSB, 16);
    }

    public function test_rejects_midi_program_bank_16(): void
    {
        $this->rejectsBank(self::SMPB, 16);
    }

    public function test_rejects_midi_drum_bank_16(): void
    {
        $this->rejectsBank(self::SMDB, 16);
    }

    public function test_rejects_shot_bank_16(): void
    {
        $this->rejectsBank(self::SOSB, 16);
    }

    public function test_rejects_stream_ring_buffer_bank_16(): void
    {
        $this->rejectsBank(self::SPSR, 16);
    }

    public function test_rejects_fx_program_bank_1(): void
    {
        $this->rejectsBank(self::SFPB, 1);
    }

    public function test_rejects_fx_output_bank_1(): void
    {
        $this->rejectsBank(self::SFOB, 1);
    }

    public function test_rejects_fx_program_work_bank_1(): void
    {
        $this->rejectsBank(self::SFPW, 1);
    }

    public function test_rejects_the_driver_type(): void
    {
        $this->rejectsType(self::SDRV);
    }

    public function test_rejects_the_multi_unit_type(): void
    {
        $this->rejectsType(self::SMLT);
    }

    public function test_rejects_an_unknown_type(): void
    {
        $this->rejectsType(0x12345678);
    }
};
