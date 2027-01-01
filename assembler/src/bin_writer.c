#include "hstrview.h"
#include "hvector.h"
#include "instructions.h"
#include "lexer.h"
#include "parser.h"
#include <stdio.h>

struct vector *bin_writer_ast_to_bin(struct node *main_node) {
    struct vector *bytes = vector_create(64, sizeof(uint8_t));

    struct node *curr = main_node;
    while(curr) {
        struct node *next = curr->next_node;

        struct operand op0 = curr->op0;
        struct operand op1 = curr->op1;

        uint8_t opcode = curr->instruction_type;

        uint8_t enc_type = instructions_get_encoding_type(curr->instruction_type);
        switch (enc_type) {
            case 0:
                {
                    uint8_t op0_0         = instructions_get_gpr_id_by_strview(&op0.pair.op0->view);
                    uint8_t op0_1         = instructions_get_gpr_id_by_strview(&op0.pair.op1->view);
                    uint8_t op1_b         = instructions_get_gpr_id_by_strview(&op1.op->view);

                    uint8_t first_byte  = (opcode << 3) | (op0_0);
                    uint8_t second_byte = (op0_1 << 5) | (op1_b << 2);

                    vector_push(bytes, &first_byte);
                    vector_push(bytes, &second_byte);
                    break;
                }
            case 1:
                {
                    uint8_t op0_b    = instructions_get_gpr_id_by_strview(&op0.op->view);
                    uint16_t op1_b   = strview_as_u16(&op1.op->view);

                    uint8_t first_byte  = (opcode << 3) | (op0_b);
                    uint8_t second_byte = (uint8_t)(op1_b >> 8);
                    uint8_t third_byte  = (uint8_t)(op1_b & 0x00FF);

                    vector_push(bytes, &first_byte);
                    vector_push(bytes, &second_byte);
                    vector_push(bytes, &third_byte);
                    break;
                }
            case 2:
                {
                    uint8_t dest_reg    = instructions_get_gpr_id_by_strview(&op0.op->view);
                    uint8_t immediate8  = strview_as_u8(&op1.op->view);

                    uint8_t first_byte  = (opcode << 3) | (dest_reg);
                    uint8_t second_byte = immediate8;

                    vector_push(bytes, &first_byte);
                    vector_push(bytes, &second_byte);
                    break;
                }
            case 3:
                {
                    uint8_t op0_b    = instructions_get_gpr_id_by_strview(&op0.op->view);
                    uint8_t op1_0_b    = instructions_get_gpr_id_by_strview(&op1.pair.op0->view);
                    uint8_t op1_1_b    = instructions_get_gpr_id_by_strview(&op1.pair.op1->view);

                    uint8_t first_byte  = (opcode << 3) | (op0_b);
                    uint8_t second_byte = (op1_0_b << 5) | (op1_1_b << 2);

                    vector_push(bytes, &first_byte);
                    vector_push(bytes, &second_byte);
                    break;
                }
            case 4:
                {
                    uint8_t first_byte  = (opcode << 3);
                    vector_push(bytes, &first_byte);
                    break;
                }
            case 5:
                {
                    uint8_t op0_b         = instructions_get_gpr_id_by_strview(&op0.op->view);

                    uint8_t first_byte  = (opcode << 3) | (op0_b);

                    vector_push(bytes, &first_byte);
                    break;
                }
            case 6:
                {
                    uint8_t dest_reg    = instructions_get_gpr_id_by_strview(&op0.op->view);
                    uint8_t src_reg     = instructions_get_gpr_id_by_strview(&op1.op->view);

                    uint8_t first_byte  = (opcode << 3) | (dest_reg);
                    uint8_t second_byte = src_reg << 5;

                    vector_push(bytes, &first_byte);
                    vector_push(bytes, &second_byte);
                    break;
                }
            case 7:
                {
                    uint8_t op0_0         = instructions_get_gpr_id_by_strview(&op0.pair.op0->view);
                    uint8_t op0_1         = instructions_get_gpr_id_by_strview(&op0.pair.op1->view);

                    uint8_t first_byte  = (opcode << 3) | (op0_0);
                    uint8_t second_byte = op0_1 << 5;

                    vector_push(bytes, &first_byte);
                    vector_push(bytes, &second_byte);
                    break;
                }
            case 8:
                {
                    uint8_t op0_0_b      = instructions_get_gpr_id_by_strview(&op0.pair.op0->view);
                    uint8_t op0_1_b      = instructions_get_gpr_id_by_strview(&op0.pair.op1->view);
                    uint16_t op1_b       = strview_as_u16(&op1.op->view);

                    uint8_t first_byte  = (opcode << 3) | (op0_0_b);
                    uint8_t second_byte = (op0_1_b << 5) | (uint8_t)(op1_b >> 11);
                    uint8_t third_byte =  (op1_b >> 3) & 0b0000011111111;
                    uint8_t fourth_byte = (op1_b & 0b0000000000000111) << 5;

                    vector_push(bytes, &first_byte);
                    vector_push(bytes, &second_byte);
                    vector_push(bytes, &third_byte);
                    vector_push(bytes, &fourth_byte);
                    break;
                }
            default: break;
        }


        curr = next;
    }

    return bytes;
}
