
module pynq_z2_top (
    input  logic       clk_125mhz_i,
    input  logic       btn0_i,
    output logic [3:0] led_o
);

    logic        clk_25mhz;
    logic        clk_locked;
    logic        rst_ni;
    logic [31:0] result;
    logic [7:0][31:0] res_all;   // 8 ô kết quả -> VIO
    logic        core_sleep;

    // Generate 25 MHz clock from 125 MHz board clock.
    clk_wiz_0 u_clk_wiz (
        .clk_in1  (clk_125mhz_i),
        .clk_out1 (clk_25mhz),
        .reset    (1'b0),
        .locked   (clk_locked)
    );

    // BTN0 is active-high; CPU reset is active-low.
    // Giữ CPU trong reset tới khi clk_wiz khoá LẦN ĐẦU. Sau đó chỉ BTN0 mới reset được CPU:
    // nguồn 125 MHz (H16) của PYNQ-Z2 chập chờn khi không cắm dây mạng -> clk_wiz mất khoá
    // thoáng qua ~1–3 s/lần; nếu nối thẳng clk_locked vào reset thì CPU bị reset liên tục (08/12).
    logic [1:0] lock_sync = '0;   // đồng bộ clk_locked về miền 125 MHz (2 FF)
    logic       locked_once = 1'b0;
    always_ff @(posedge clk_125mhz_i) begin
        lock_sync <= {lock_sync[0], clk_locked};
        if (lock_sync[1]) locked_once <= 1'b1;
    end

    assign rst_ni = ~btn0_i & locked_once;

    cv32e40p_system_top u_cpu_system (
        .clk_i        (clk_25mhz),
        .rst_ni       (rst_ni),
        .result_o     (result),
        .res_all_o    (res_all),
        .core_sleep_o (core_sleep)
    );

    assign led_o = result[3:0];

    // VIO: đọc 7 ô kết quả 32 bit qua JTAG trong Hardware Manager
    vio_0 u_vio (
        .clk       (clk_25mhz),
        .probe_in0 (res_all[0]),
        .probe_in1 (res_all[1]),
        .probe_in2 (res_all[2]),
        .probe_in3 (res_all[3]),
        .probe_in4 (res_all[4]),
        .probe_in5 (res_all[5]),
        .probe_in6 (res_all[6]),
        .probe_in7 (res_all[7])
    );

endmodule
