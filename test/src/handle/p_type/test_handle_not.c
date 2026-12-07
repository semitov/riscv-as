#include "error.h"
#include "instruction.h"
#include "unity.h"

#include <string.h>

static instruction instr;
static assembler_ctx ctx;

void setUp(void){
	instr.name = "not";
	instr.opcode = 0x13;
	instr.funct3 = 0x4;
	instr.funct7 = 0x00;
	instr.type = 'P';
	memset(&ctx, 0, sizeof(ctx));
}

void tearDown(void){

}

void test_handle_p_type_valid(void){
	pseudo_expansion expansion;

	TEST_ASSERT_EQUAL(ASSEMBLER_OK, expand_pseudo_instr(&ctx, &instr, "not x1, x2", 0, &expansion));
	TEST_ASSERT_EQUAL(1, expansion.count);
	TEST_ASSERT_EQUAL_STRING("xori", expansion.instructions[0]->name);
}

void test_handle_p_type_should_fail(void){
	pseudo_expansion expansion;

	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, NULL, "not x1, x2", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, NULL, 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "not x1, x2", 0, NULL));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "not", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "not x1", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "not x1, # comment", 0, &expansion));
}
