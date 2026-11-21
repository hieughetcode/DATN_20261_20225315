
module pynq_z2_top (
    input  logic       clk_125mhz_i,
    input  logic       btn0_i,
    output logic [3:0] led_o
);

    logic        clk_25mhz;
    logic        clk_locked;
    logic        rst_ni;
    logic [31:0] result;
    logic        core_sleep;

    // Generate 25 MHz clock from 125 MHz board clock.
    clk_wiz_0 u_clk_wiz (
        .clk_in1  (clk_125mhz_i),
        .clk_out1 (clk_25mhz),
        .reset    (1'b0),
        .locked   (clk_locked)
    );

    // BTN0 is active-high; CPU reset is active-low.
    // Keep CPU in reset until the generated clock is stable.
    assign rst_ni = ~btn0_i & clk_locked;

    cv32e40p_system_top u_cpu_system (
        .clk_i        (clk_25mhz),
        .rst_ni       (rst_ni),
        .result_o     (result),
        .core_sleep_o (core_sleep)
    );

    assign led_o = result[3:0];

endmodule
