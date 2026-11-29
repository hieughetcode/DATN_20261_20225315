`timescale 1ns/1ps
module tb_dp_ram;
    localparam int WORDS = 8192;
    localparam int AW    = $clog2(WORDS);   // 13 bit địa chỉ

    // Clock chu kỳ 10 ns
    logic clk = 0;
    always #5 clk = ~clk;

    logic          a_en;  logic [AW-1:0] a_addr;  logic [31:0] a_rdata;
    logic          b_en;  logic [3:0]    b_we;    logic [AW-1:0] b_addr;
    logic [31:0]   b_wdata, b_rdata;
    int            errors = 0;

    // Gắn RAM cần kiểm tra (nối cổng THEO TÊN)
    dp_ram #(.WORDS(WORDS)) dut (
        .clk_i(clk),
        .a_en_i(a_en), .a_addr_i(a_addr), .a_rdata_o(a_rdata),
        .b_en_i(b_en), .b_we_i(b_we), .b_addr_i(b_addr),
        .b_wdata_i(b_wdata), .b_rdata_o(b_rdata)
    );

    // Thủ tục: ghi qua cổng B
    task automatic write_b(input logic [AW-1:0] addr, input logic [3:0] we,
                           input logic [31:0] data);
        @(negedge clk);  b_en = 1; b_we = we; b_addr = addr; b_wdata = data;
        @(negedge clk);  b_en = 0; b_we = 0;
    endtask

    // Thủ tục: đọc qua cổng A rồi so với giá trị mong đợi
    task automatic read_a_check(input logic [AW-1:0] addr, input logic [31:0] exp);
        @(negedge clk);  a_en = 1; a_addr = addr;
        @(negedge clk);  a_en = 0;                 // 1 chu kỳ sau mới có dữ liệu
        if (a_rdata !== exp) begin
            $display("FAIL A[%0d] = %h, expected %h", addr, a_rdata, exp);
            errors++;
        end else
            $display("OK   A[%0d] = %h", addr, a_rdata);
    endtask

    initial begin
        a_en = 0; b_en = 0; b_we = 0; a_addr = 0; b_addr = 0; b_wdata = 0;

        // Test 1: ghi nguyên word (giống sw)
        write_b(5, 4'b1111, 32'hDEADBEEF);
        read_a_check(5, 32'hDEADBEEF);

        // Test 2: ghi 1 byte ở byte 1 (giống sb)
        write_b(5, 4'b0010, 32'h0000AA00);
        read_a_check(5, 32'hDEADAAEF);

        // Test 3: ghi 2 byte cao (giống sh)
        write_b(7, 4'b1111, 32'h11223344);
        write_b(7, 4'b1100, 32'h55660000);
        read_a_check(7, 32'h55663344);

        if (errors == 0) $display("PASS: dp_ram OK");
        else             $display("FAIL: %0d errors", errors);
        $finish;
    end
endmodule