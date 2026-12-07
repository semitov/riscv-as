#include "error.h"
#include "instruction.h"
#include "unity.h"

#include <string.h>

static instruction instr;
static assembler_ctx ctx;

void setUp(void){
	instr.name = "ret";
	instr.opcode = 0x67;
	instr.funct3 = 0x0;
	instr.funct7 = 0x00;
	instr.type = 'P';
	memset(&ctx, 0, sizeof(ctx));
}

void tearDown(void){

}

void test_handle_p_type_should_fail(void){
	pseudo_expansion expansion;

	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, NULL, "ret", 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, NULL, 0, &expansion));
	TEST_ASSERT_EQUAL(ASSEMBLER_PARSE_ERROR, expand_pseudo_instr(&ctx, &instr, "ret", 0, NULL));
	TEST_ASSERT_EQUAL(ASSEMBLER_JUMP_NOT_IMPLEMENTED, expand_pseudo_instr(&ctx, &instr, "ret", 0, &expansion));
}
