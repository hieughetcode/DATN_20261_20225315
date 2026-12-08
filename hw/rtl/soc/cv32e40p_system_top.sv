module cv32e40p_system_top #(
    parameter string INIT_FILE = "firmware.mem"     // chương trình nạp vào RAM
) (
    input  logic        clk_i,
    input  logic        rst_ni,
    output logic [31:0] result_o,
    output logic [7:0][31:0] res_all_o,   // cả 8 ô kết quả, nối ra VIO
    output logic        core_sleep_o
);

    // ===== Bản đồ địa chỉ =====
    // 0x0000_0000 – 0x0000_7FFF : RAM 32 KB (addr[31:28] = 0)
    // 0x1000_0000 – 0x1000_001C : 8 thanh ghi kết quả (addr[31:28] = 1, ô = addr[4:2])
    localparam int MEM_WORDS = 8192;

    // CPU instruction interface
    logic        instr_req, instr_gnt, instr_rvalid;
    logic [31:0] instr_addr, instr_rdata;
    logic        instr_rvalid_q;

    // CPU data interface
    logic        data_req, data_gnt, data_rvalid, data_we;
    logic [3:0]  data_be;
    logic [31:0] data_addr, data_wdata, data_rdata;
    logic        data_rvalid_q;

    logic        irq_ack;
    logic [4:0]  irq_id;
    logic        debug_havereset, debug_running, debug_halted;

    // ===== Giải mã địa chỉ dữ liệu =====
    logic sel_ram, sel_res;          // yêu cầu đang trỏ vào RAM hay thanh ghi KQ
    logic sel_res_q;                 // nhớ lại: lần đọc trước là của thiết bị nào
    assign sel_ram = (data_addr[31:28] == 4'h0);
    assign sel_res = (data_addr[31:28] == 4'h1);

    // ===== RAM dual-port =====
    logic [31:0] ram_rdata;

    dp_ram #(
        .WORDS     (MEM_WORDS),
        .INIT_FILE (INIT_FILE)
    ) u_ram (
        .clk_i     (clk_i),
        // Cổng A – lệnh
        .a_en_i    (instr_req),
        .a_addr_i  (instr_addr[14:2]),
        .a_rdata_o (instr_rdata),
        // Cổng B – dữ liệu
        .b_en_i    (data_req & sel_ram),
        .b_we_i    (data_we ? data_be : 4'b0000),
        .b_addr_i  (data_addr[14:2]),
        .b_wdata_i (data_wdata),
        .b_rdata_o (ram_rdata)
    );

    // ===== Bắt tay với CPU: luôn nhận, trả dữ liệu sau 1 chu kỳ =====
    assign instr_gnt = 1'b1;
    assign data_gnt  = 1'b1;

    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni) begin
            instr_rvalid_q <= 1'b0;
            data_rvalid_q  <= 1'b0;
            sel_res_q      <= 1'b0;
        end else begin
            instr_rvalid_q <= instr_req;
            data_rvalid_q  <= data_req;
            sel_res_q      <= sel_res;
        end
    end

    assign instr_rvalid = instr_rvalid_q;
    assign data_rvalid  = data_rvalid_q;

    // ===== Dãy 8 thanh ghi kết quả: 0x1000_0000 + 4*i, i = data_addr[4:2] =====
    logic [7:0][31:0] res_q;
    logic [2:0]       res_idx_q;   // nhớ ô vừa truy cập để trả dữ liệu ở chu kỳ sau

    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni)
            res_q <= '0;
        else if (data_req & data_we & sel_res)
            res_q[data_addr[4:2]] <= data_wdata;
    end

    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni)       res_idx_q <= 3'd0;
        else if (data_req) res_idx_q <= data_addr[4:2];
    end

    assign result_o  = res_q[0];   // ô 0 -> LED
    assign res_all_o = res_q;      // cả 8 ô -> VIO

    // Dữ liệu trả về CPU: lấy từ thanh ghi KQ hay từ RAM
    assign data_rdata = sel_res_q ? res_q[res_idx_q] : ram_rdata;

    // Instantiate the CV32E40P processor.
    cv32e40p_top #(
        .COREV_PULP        (0),
        .COREV_CLUSTER     (0),
        .FPU               (0),
        .ZFINX             (0),
        .NUM_MHPMCOUNTERS  (1)
    ) cpu_i (
        .clk_i              (clk_i),
        .rst_ni             (rst_ni),

        .pulp_clock_en_i    (1'b0),
        .scan_cg_en_i       (1'b0),

        .boot_addr_i        (32'h00000000),
        .mtvec_addr_i       (32'h00000080),
        .dm_halt_addr_i     (32'h1A110800),
        .hart_id_i          (32'h00000000),
        .dm_exception_addr_i(32'h1A110808),

        .instr_req_o        (instr_req),
        .instr_gnt_i        (instr_gnt),
        .instr_rvalid_i     (instr_rvalid),
        .instr_addr_o       (instr_addr),
        .instr_rdata_i      (instr_rdata),

        .data_req_o         (data_req),
        .data_gnt_i         (data_gnt),
        .data_rvalid_i      (data_rvalid),
        .data_we_o          (data_we),
        .data_be_o          (data_be),
        .data_addr_o        (data_addr),
        .data_wdata_o       (data_wdata),
        .data_rdata_i       (data_rdata),

        .irq_i              (32'b0),
        .irq_ack_o          (irq_ack),
        .irq_id_o           (irq_id),

        .debug_req_i        (1'b0),
        .debug_havereset_o  (debug_havereset),
        .debug_running_o    (debug_running),
        .debug_halted_o     (debug_halted),

        .fetch_enable_i     (1'b1),
        .core_sleep_o       (core_sleep_o)
    );

endmodule
