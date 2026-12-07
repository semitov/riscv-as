unity = subproject('unity')
unity_dependency = unity.get_variable('unity_dep')
unity_gen_runner = unity.get_variable('gen_test_runner')

# Map of tests names -> source path is relative to test/
unit_tests = {
    # R-type
    'handle_add':   'src' / 'handle' / 'r_type' / 'test_handle_add.c',
    'handle_sub':   'src' / 'handle' / 'r_type' / 'test_handle_sub.c',
    'handle_xor':   'src' / 'handle' / 'r_type' / 'test_handle_xor.c',
    'handle_or':    'src' / 'handle' / 'r_type' / 'test_handle_or.c',
    'handle_and':   'src' / 'handle' / 'r_type' / 'test_handle_and.c',
    'handle_sll':   'src' / 'handle' / 'r_type' / 'test_handle_sll.c',
    'handle_srl':   'src' / 'handle' / 'r_type' / 'test_handle_srl.c',
    'handle_sra':   'src' / 'handle' / 'r_type' / 'test_handle_sra.c',
    'handle_slt':   'src' / 'handle' / 'r_type' / 'test_handle_slt.c',
    'handle_sltu':  'src' / 'handle' / 'r_type' / 'test_handle_sltu.c',
    # I-type
    'handle_addi':  'src' / 'handle' / 'i_type' / 'test_handle_addi.c',
    'handle_xori':  'src' / 'handle' / 'i_type' / 'test_handle_xori.c',
    'handle_ori':   'src' / 'handle' / 'i_type' / 'test_handle_ori.c',
    'handle_andi':  'src' / 'handle' / 'i_type' / 'test_handle_andi.c',
    'handle_slli':  'src' / 'handle' / 'i_type' / 'test_handle_slli.c',
    'handle_srli':  'src' / 'handle' / 'i_type' / 'test_handle_srli.c',
    'handle_srai':  'src' / 'handle' / 'i_type' / 'test_handle_srai.c',
    'handle_slti':  'src' / 'handle' / 'i_type' / 'test_handle_slti.c',
    'handle_sltiu': 'src' / 'handle' / 'i_type' / 'test_handle_sltiu.c',
    'handle_lb':    'src' / 'handle' / 'i_type' / 'test_handle_lb.c',
    'handle_lh':    'src' / 'handle' / 'i_type' / 'test_handle_lh.c',
    'handle_lw':    'src' / 'handle' / 'i_type' / 'test_handle_lw.c',
    'handle_lbu':   'src' / 'handle' / 'i_type' / 'test_handle_lbu.c',
    'handle_lhu':   'src' / 'handle' / 'i_type' / 'test_handle_lhu.c',
    # S-type
    'handle_sb':    'src' / 'handle' / 's_type' / 'test_handle_sb.c',
    'handle_sh':    'src' / 'handle' / 's_type' / 'test_handle_sh.c',
    'handle_sw':    'src' / 'handle' / 's_type' / 'test_handle_sw.c',
    # U-type
    'handle_auipc': 'src' / 'handle' / 'u_type' / 'test_handle_auipc.c',
    'handle_lui':   'src' / 'handle' / 'u_type' / 'test_handle_lui.c',
    # B-type
    'handle_beq':   'src' / 'handle' / 'b_type' / 'test_handle_beq.c',
    'handle_bne':   'src' / 'handle' / 'b_type' / 'test_handle_bne.c',
    'handle_blt':   'src' / 'handle' / 'b_type' / 'test_handle_blt.c',
    'handle_bge':   'src' / 'handle' / 'b_type' / 'test_handle_bge.c',
    'handle_bltu':  'src' / 'handle' / 'b_type' / 'test_handle_bltu.c',
    'handle_bgeu':  'src' / 'handle' / 'b_type' / 'test_handle_bgeu.c',
    # P-type
    'handle_li':             'src' / 'handle' / 'p_type' / 'test_handle_li.c',
    'handle_la':             'src' / 'handle' / 'p_type' / 'test_handle_la.c',
    'handle_mv':             'src' / 'handle' / 'p_type' / 'test_handle_mv.c',
    'handle_neg':            'src' / 'handle' / 'p_type' / 'test_handle_neg.c',
    'handle_nop':            'src' / 'handle' / 'p_type' / 'test_handle_nop.c',
    'handle_not':            'src' / 'handle' / 'p_type' / 'test_handle_not.c',
    'handle_ret':            'src' / 'handle' / 'p_type' / 'test_handle_ret.c',
    'handle_seqz':           'src' / 'handle' / 'p_type' / 'test_handle_seqz.c',
    'handle_snez':           'src' / 'handle' / 'p_type' / 'test_handle_snez.c',
    'handle_unknown_pseudo': 'src' / 'handle' / 'p_type' / 'test_handle_unknown_pseudo.c',
}

foreach name, test_file : unit_tests
    test_exe = executable(
        'test_' + name,
        sources: [
            test_file,
            unity_gen_runner.process(test_file),
        ],
        include_directories: incdirs,
        link_with: assembler_core_lib,
        dependencies: [unity_dependency],
    )

    test(name, test_exe)
endforeach