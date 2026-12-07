#include "error.h"
#include "instruction.h"
#include "unity.h"

#include <string.h>

static instruction instr;
static assembler_ctx ctx;

void setUp(void){
	instr.name = "la";
	instr.opcode = 0x17;
	instr.funct3 = 0x0;
	instr.funct7 = 0x00;
	instr.type = 'P';
	memset(&ctx, 0, sizeof(ctx));
}

void tearDown(void){

}

void test_handle_p_type_valid(void){
	pseudo_expansion expansion;

	TEST_ASSERT_TRUE(symtable_insert(&ctx.table, "my_var", 0x10));
	TEST_ASSERT_EQUAL(ASSEMBLER_OK, expand_pseudo_instr(&ctx, &instr, "la x1, my_var", 0, &expansion));
	TEST_ASSERT_EQUAL(2, expansion.count);
	TEST_ASSERT_EQUAL_STRING("auipc", expansion.instructions[0]->name);
	TEST_ASSERT_EQUAL_STRING("addi", expansion.instructions[1]->name);
}

void test_handle_p_type_should_fail(void){
	pseudo_expansion expansion;

	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, NULL, "la x1, my_var", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, NULL, 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "la x1, my_var", 0, NULL));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "la x1", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "la x1,", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_SYM_NOT_FOUND, expand_pseudo_instr(&ctx, &instr, "la x1, missing_sym", 0, &expansion));
}
