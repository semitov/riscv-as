#include "error.h"
#include "instruction.h"
#include "unity.h"
#include <string.h>

static instruction instr;
static assembler_ctx ctx;

void setUp(void){
	memset(&ctx, 0, sizeof(ctx));
	instr.name = "auipc";
	instr.opcode = 0x17;
	instr.funct3 = 0x0;
	instr.funct7 = 0x00;
	instr.type = 'U';
}
void tearDown(void){

}

void test_handle_u_type_registers(void){
	uint8_t rd_val;
	int32_t res;
	instruction *ptr = &instr;
	char *registers[32] = {"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10",
		"x11", "x12", "x13", "x14", "x15", "x16", "x17", "x18", "x19", "x20",
		"x21", "x22", "x23", "x24", "x25", "x26", "x27", "x28", "x29", "x30", "x31"};
	char *aliases[32] = {
		"zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2", "s0", "s1",
		"a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "s2", "s3",
		"s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11", "t3", "t4", "t5", "t6"};
	for(size_t i = 0; i < 32; i++){
		for(int32_t k = INT20_MIN; k <= INT20_MAX; k += 49152){
			TEST_ASSERT_EQUAL( 0 ,handle_u_type_instr(&instr, registers[i], &rd_val, k, &res));
			TEST_ASSERT_EQUAL( ASSEMBLE_U_TYPE(ptr, rd_val, k), res);

			TEST_ASSERT_EQUAL( 0 ,handle_u_type_instr(&instr, aliases[i], &rd_val, k, &res));
			TEST_ASSERT_EQUAL( ASSEMBLE_U_TYPE(ptr, rd_val, k), res);
		}
	}
}

void test_handle_u_type_should_fail(void){
	uint8_t rd_val;
	int32_t res, good_imm;
	char *rd;
	good_imm = 0x123;
	rd = "x32";
	TEST_ASSERT_EQUAL( ASSEMBLER_INVALID_REGISTER, handle_u_type_instr(&instr, rd, &rd_val, good_imm, &res));
	TEST_ASSERT_EQUAL( ASSEMBLER_INVALID_IMMEDIATE, encode(&ctx, &instr, "auipc x1, 1048576", "auipc", &res));
	TEST_ASSERT_EQUAL( ASSEMBLER_INVALID_IMMEDIATE, encode(&ctx, &instr, "auipc x1, -524289", "auipc", &res));
}
