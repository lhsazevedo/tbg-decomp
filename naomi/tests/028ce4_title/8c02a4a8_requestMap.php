<?php

declare(strict_types=1);

use Lhsazevedo\Sh4ObjTest\TestCase;

return new class extends TestCase {
    private function shouldCopy(): void
    {
        $this->shouldCall('__quick_evn_mvn')->do(function () {
            $src = $this->registers[2]->value;
            $dst = $this->registers[1]->value;
            for ($i = 0; $i < $this->registers[0]->value; $i++) {
                $this->memory->writeUInt8($dst + $i, $this->readUInt8($src + $i));
            }
        });
    }

    private function request(int $course, string $parts, string $dat, string $pvm): void
    {
        $this->setSize('_CourseMenuRequestSysResgrp_8c018568', 4);
        $this->setSize('__quick_evn_mvn', 4);
        $this->initUint32($this->addressOf('_var_courseVariants_8c1d9138') + 4, $course);
        $group = $this->alloc(0x0c);

        $this->call('_requestMap_8c02a4a8')->with($group);

        $this->shouldCopy();
        $this->shouldWriteLong($group, -1);
        $info = 0xffffd8 + ($course >= 2 ? 16 : 0);
        $this->shouldCall('_CourseMenuRequestSysResgrp_8c018568')->with($group, $info)->do(
            function () use ($info, $parts, $dat, $pvm) {
                foreach ([$parts, $dat, $pvm] as $i => $name) {
                    $string = $this->memory->readUInt32($info + $i * 4)->value;
                    for ($j = 0; $j < strlen($name); $j++) {
                        if ("{$this->readUInt8($string + $j)}" !== (string) ord($name[$j])) {
                            throw new \Exception("info $i is not $name");
                        }
                    }
                }
                if ($this->memory->readUInt32($info + 12)->value != 1) {
                    throw new \Exception('tex count is not 1');
                }
            }
        );
    }

    public function test_shinjuku(): void
    {
        $this->request(1, 'all_map_parts_si.dat', 'all_map_si.dat', 'all_map_si.pvm');
    }

    public function test_wangan(): void
    {
        $this->request(2, 'all_map_parts_wa.dat', 'all_map_wa.dat', 'all_map_wa.pvm');
    }
};
