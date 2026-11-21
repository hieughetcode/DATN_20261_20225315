
`timescale 1ns / 1ps

module tb_cv32e40p_system;

    // Testbench signals
    logic        clk_i;
    logic        rst_ni;
    logic [31:0] result_o;
    logic        core_sleep_o;

    // Instantiate the system under test (DUT)
    cv32e40p_system_top dut (
        .clk_i        (clk_i),
        .rst_ni       (rst_ni),
        .result_o     (result_o),
        .core_sleep_o (core_sleep_o)
    );

    // Generate a 100 MHz clock: period = 10 ns
    initial begin
        clk_i = 1'b0;
        forever #5 clk_i = ~clk_i;
    end

    // Apply reset, then check the program result
    initial begin
        rst_ni = 1'b0;

        // Hold reset for 5 clock cycles
        repeat (5) @(posedge clk_i);

        // Release active-low reset
        @(negedge clk_i);
        rst_ni = 1'b1;

        $display("Simulation started.");

        // Allow up to 500 clock cycles for the program
        repeat (500) @(posedge clk_i);
        #1;

        if (result_o === 32'd42) begin
            $display("PASS: result_o = %0d (0x%08h)",
                     result_o, result_o);
        end else begin
            $display("FAIL: result_o = %0d (0x%08h)",
                     result_o, result_o);
            $display("Expected: 42 (0x0000002A)");
        end

        $finish;
    end

endmodule
