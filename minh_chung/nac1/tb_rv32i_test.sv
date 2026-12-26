`timescale 1ns / 1ps

// Testbench cho sw/tests/rv32i_test.c: 7 nhom lenh RV32I + nhan ma tran 4x4, in PASS/FAIL tung muc.
// O 1 = mat na 7 bit (bit i = nhom i dung), O 2..5 = tong tung hang C = A x B, O 6 = tong C.
module tb_rv32i_test;

    logic        clk_i;
    logic        rst_ni;
    logic [31:0] result_o;
    logic        core_sleep_o;

    cv32e40p_system_top dut (
        .clk_i        (clk_i),
        .rst_ni       (rst_ni),
        .result_o     (result_o),
        .res_all_o    (),
        .core_sleep_o (core_sleep_o)
    );

    initial begin
        clk_i = 1'b0;
        forever #5 clk_i = ~clk_i;
    end

    initial begin
        string       grp_name [7];
        string       mat_name [5];
        int unsigned mat_exp  [5];
        int          pass_count;
        int          total;
        bit          ok;

        grp_name[0] = "Nhom 1 - So hoc      (add, sub)                        ";
        grp_name[1] = "Nhom 2 - Logic       (and, or, xor)                    ";
        grp_name[2] = "Nhom 3 - Dich bit    (sll, srl, sra)                   ";
        grp_name[3] = "Nhom 4 - So sanh     (slt, sltu)                       ";
        grp_name[4] = "Nhom 5 - Load/Store  (lw, lh, lhu, lb, lbu, sw, sh, sb)";
        grp_name[5] = "Nhom 6 - Re nhanh    (beq, bne, blt, bge, bltu, bgeu)  ";
        grp_name[6] = "Nhom 7 - Nhay/Hang   (lui, auipc, jal, jalr)           ";

        mat_name[0] = "Ma tran 4x4 - tong hang 0 cua C ";  mat_exp[0] = 420;
        mat_name[1] = "Ma tran 4x4 - tong hang 1 cua C ";  mat_exp[1] = 964;
        mat_name[2] = "Ma tran 4x4 - tong hang 2 cua C ";  mat_exp[2] = 1508;
        mat_name[3] = "Ma tran 4x4 - tong hang 3 cua C ";  mat_exp[3] = 2052;
        mat_name[4] = "Ma tran 4x4 - tong toan bo C    ";  mat_exp[4] = 4944;

        pass_count = 0;
        total      = 12;

        rst_ni = 1'b0;
        repeat (5) @(posedge clk_i);
        @(negedge clk_i);
        rst_ni = 1'b1;

        fork
            wait (result_o == 32'h600D600D || result_o[31:20] == 12'hBAD);
            repeat (1000000) @(posedge clk_i);
        join_any

        $display("");
        $display("==================================================================");
        $display("  KIEM TRA LOI CV32E40P: TAP LENH RV32I + NHAN MA TRAN 4x4");
        $display("==================================================================");
        $display("  Phan 1: Tap lenh RV32I");
        for (int i = 0; i < 7; i++) begin
            ok = dut.res_q[1][i];
            if (ok) pass_count++;
            $display("    %s : %s", grp_name[i], ok ? "PASS" : "FAIL");
        end

        $display("  Phan 2: C = A x B, A = B = [1..16] (4x4)");
        for (int i = 0; i < 5; i++) begin
            ok = (dut.res_q[i+2] == mat_exp[i]);
            if (ok) pass_count++;
            $display("    %s : %s  (doc duoc %0d, dung %0d)",
                     mat_name[i], ok ? "PASS" : "FAIL", dut.res_q[i+2], mat_exp[i]);
        end

        $display("------------------------------------------------------------------");
        $display("  So luong PASS: %0d/%0d", pass_count, total);
        if (result_o == 32'h600D600D)
            $display("  Ma ket thuc  : 0x%08h -> PASS", result_o);
        else if (result_o[31:20] == 12'hBAD)
            $display("  Ma ket thuc  : 0x%08h -> FAIL", result_o);
        else
            $display("  Ma ket thuc  : TIMEOUT (chua thay 600D600D / BAD)");
        $display("==================================================================");
        $finish;
    end

endmodule
