#include "error.h"
#include "instruction.h"
#include "unity.h"

#include <string.h>

static instruction instr;
static assembler_ctx ctx;

void setUp(void){
	instr.name = "li";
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

	TEST_ASSERT_EQUAL(ASSEMBLER_OK, expand_pseudo_instr(&ctx, &instr, "li x1, 42", 0, &expansion));
	TEST_ASSERT_EQUAL(1, expansion.count);
	TEST_ASSERT_EQUAL_STRING("addi", expansion.instructions[0]->name);

	TEST_ASSERT_EQUAL(ASSEMBLER_OK, expand_pseudo_instr(&ctx, &instr, "li x1, 4096", 0, &expansion));
	TEST_ASSERT_EQUAL(1, expansion.count);
	TEST_ASSERT_EQUAL_STRING("lui", expansion.instructions[0]->name);

	TEST_ASSERT_EQUAL(ASSEMBLER_OK, expand_pseudo_instr(&ctx, &instr, "li x1, 0x12345678", 0, &expansion));
	TEST_ASSERT_EQUAL(2, expansion.count);
	TEST_ASSERT_EQUAL_STRING("lui", expansion.instructions[0]->name);
	TEST_ASSERT_EQUAL_STRING("addi", expansion.instructions[1]->name);
}

void test_handle_p_type_should_fail(void){
	pseudo_expansion expansion;

	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, NULL, "li x1, 42", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, NULL, 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "li x1, 42", 0, NULL));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "li x1", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "li x1, not_a_num", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_INVALID_IMMEDIATE, expand_pseudo_instr(&ctx, &instr, "li x1, 2147483648", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_INVALID_IMMEDIATE, expand_pseudo_instr(&ctx, &instr, "li x1, -2147483649", 0, &expansion));
}
