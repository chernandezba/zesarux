"""Pruebas de regresión para la preconversión de Canciones QL.

Este archivo no genera cancionesql.bas. Comprueba las funciones de
preconvert_canql.py que unen llamadas zxqplay y ajustan voces, bucles,
silencios y mezclador sin alterar el flujo del programa BASIC.

Ejecutar desde este directorio: python3 test_preconvert_canql.py
"""

import unittest

from preconvert_canql import finite_tone_loop, inline_music_subroutines, join_fragments, join_mixer, queue_bytes, silent_frames


class JoinFragmentsTests(unittest.TestCase):
    """Detecta cambios de duración o de flujo al optimizar fragmentos."""

    def test_padding_and_new_voice(self):
        lines = ['10 zxqplay1 "v15o4l9C",10,0,10,""',
                 '20 zxqplay2 "v15o4l9D",10,0,"v15o4l19E",20,0,20,""']
        result = join_fragments(lines, {10})
        self.assertEqual(result, [
            '10 zxqplay2 "v15o4l9Cv15o4l9Dv0l9p",30,0,'
            '"v0l9pv15o4l19E",30,0,30,""'])

    def test_jump_target_is_preserved(self):
        lines = ['10 zxqplay1 "l9C",10,0,10,""',
                 '20 zxqplay1 "l9D",10,0,10,""']
        self.assertEqual(join_fragments(lines, {20}), lines)

    def test_control_flow_is_a_barrier(self):
        for barrier in ['PAUSE 50', 'FOR i=1 TO 2', 'RETURN']:
            lines = ['10 zxqplay1 "l9C",10,0,10,"":' + barrier +
                     ':zxqplay1 "l9D",10,0,10,""']
            self.assertEqual(join_fragments(lines, set()), lines)

    def test_queue_limit(self):
        music = 'l9' + 'C' * 600
        lines = [f'{n} zxqplay1 "{music}",6000,0,6000,""' for n in (10, 20)]
        self.assertEqual(join_fragments(lines, set()), lines)
        self.assertEqual(queue_bytes(music), 1802)

    def test_silence_counts_extra_tick(self):
        self.assertEqual(silent_frames(257), 'v0l255pl0p')

    def test_loop_ends_mid_note(self):
        self.assertEqual(finite_tone_loop('v15l9CD', 25), 'v15l9CDv15l9l4C')
        self.assertIsNone(finite_tone_loop('n3l9C', 25))
        self.assertIsNone(finite_tone_loop('v15', 25))

    def test_finite_loop_can_join(self):
        result = join_fragments(['10 zxqplay1 "l9C",10,1,20,""',
                                 '20 zxqplay1 "l9D",10,0,10,""'], set())
        self.assertEqual(result, ['10 zxqplay1 "l9Cl9Cl9D",30,0,30,""'])

    def test_noise_loop_timing(self):
        self.assertEqual(finite_tone_loop('n3l8C', 15, noise=True), 'n3l8Cn3l8l3C')
        self.assertEqual(finite_tone_loop('n3l8C', 11, noise=True), 'n3l8Cn3')

    def test_mixer_offset_and_reset(self):
        self.assertEqual(join_mixer('00000220', '00005230', 100),
                         '000002200010024800105230')
        self.assertEqual(join_mixer('00000220', '00000230', 100),
                         '0000022000100230')
        self.assertEqual(join_mixer('00000220', '', 100), '0000022000100248')

    def test_noise_fragments_join(self):
        result = join_fragments(['10 zxqplay1 "n3l8C",10,1,20,"00000220"',
                                 '20 zxqplay1 "n0l9D",10,0,10,""'], set())
        self.assertEqual(result, ['10 zxqplay1 "n3l8Cn3l8Cn0l9D",30,0,30,"0000022000020248"'])

    def test_only_literal_music_subroutines_inline(self):
        music = 'zxqplay1 "l9C",10,0,10,""'
        lines = ['10 GO SUB 100:RETURN', '100 ' + music, '110 RETURN']
        self.assertEqual(inline_music_subroutines(lines)[0], '10 ' + music + ':RETURN')
        lines.insert(2, '105 PAUSE 50')
        self.assertEqual(inline_music_subroutines(lines)[0], lines[0])


if __name__ == '__main__':
    unittest.main()
