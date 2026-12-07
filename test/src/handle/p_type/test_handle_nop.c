#include "error.h"
#include "instruction.h"
#include "unity.h"

#include <string.h>

static instruction instr;
static assembler_ctx ctx;

void setUp(void){
	instr.name = "nop";
	instr.opcode = 0x13;
	instr.funct3 = 0x0;
	instr.funct7 = 0x00;
	instr.type = 'P';
	memset(&ctx, 0, sizeof(ctx));
}

void tearDown(void){

}

void test_handle_p_type_valid(void){
	pseudo_expansion expansion;

	TEST_ASSERT_EQUAL(ASSEMBLER_OK, expand_pseudo_instr(&ctx, &instr, "nop", 0, &expansion));
	TEST_ASSERT_EQUAL(1, expansion.count);
	TEST_ASSERT_EQUAL_STRING("addi", expansion.instructions[0]->name);
	TEST_ASSERT_EQUAL_STRING("addi zero, zero, 0", expansion.lines[0]);
}

void test_handle_p_type_should_fail(void){
	pseudo_expansion expansion;

	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, NULL, "nop", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, NULL, 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "nop", 0, NULL));
}
