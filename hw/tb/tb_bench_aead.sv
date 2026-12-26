`timescale 1ns / 1ps

// Testbench chạy sw/tests/bench_aead.c (PA0 hoặc PA1): in mỗi lần result_o đổi giá trị,
// dừng khi gặp mã kết thúc 0x600D600D (mọi kiểm tra đúng) hoặc 0xBAD0nnnn (nnnn kiểm tra sai), tối đa 100 000 000 chu kỳ.
module tb_bench_aead;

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

    // Clock 100 MHz trong mô phỏng (số chu kỳ không phụ thuộc tần số)
    initial begin
        clk_i = 1'b0;
        forever #5 clk_i = ~clk_i;
    end

    // In mỗi giá trị chương trình ghi ra
    always @(result_o) begin
        if (rst_ni)
            $display("[%0t ps] result_o = %0d (0x%08h)", $time, result_o, result_o);
    end

    initial begin
        rst_ni = 1'b0;
        repeat (5) @(posedge clk_i);
        @(negedge clk_i);
        rst_ni = 1'b1;
        $display("Simulation started.");

        fork
            wait (result_o == 32'h600D600D || result_o[31:20] == 12'hBAD);
            repeat (100000000) @(posedge clk_i);   // PA0 1089 KAT ≈ 40 triệu chu kỳ
        join_any

        if (result_o == 32'h600D600D)
            $display("PASS: 1089 KAT + thong diep dai dung (600D600D)");
        else if (result_o[31:20] == 12'hBAD)
            $display("FAIL: %0d kiem tra sai", result_o[19:0]);
        else
            $display("TIMEOUT: chua thay ma ket thuc");

        // Đọc 8 ô kết quả (ý nghĩa từng ô: xem đầu file sw/tests/bench_aead.c)
        for (int i = 1; i <= 7; i++)
            $display("O %0d: %0d (0x%0h)", i, dut.res_q[i], dut.res_q[i]);
        $finish;
    end

endmodule
