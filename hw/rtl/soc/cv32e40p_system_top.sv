
module cv32e40p_system_top (
    input  logic        clk_i,
    input  logic        rst_ni,
    output logic [31:0] result_o,
    output logic        core_sleep_o
);

    localparam int MEM_WORDS = 256;

    logic [31:0] imem [0:MEM_WORDS-1];
    logic [31:0] dmem [0:MEM_WORDS-1];

    // CPU instruction interface
    logic        instr_req;
    logic        instr_gnt;
    logic        instr_rvalid;
    logic [31:0] instr_addr;
    logic [31:0] instr_rdata;
    logic        instr_rvalid_q;
    logic [31:0] instr_rdata_q;

    // CPU data interface
    logic        data_req;
    logic        data_gnt;
    logic        data_rvalid;
    logic        data_we;
    logic [3:0]  data_be;
    logic [31:0] data_addr;
    logic [31:0] data_wdata;
    logic [31:0] data_rdata;
    logic        data_rvalid_q;
    logic [31:0] data_rdata_q;

    logic        irq_ack;
    logic [4:0]  irq_id;
    logic        debug_havereset;
    logic        debug_running;
    logic        debug_halted;

    integer i;
    integer b;

    // Initialize instruction memory with NOP instructions.
    // Then install a small test program.
    initial begin
        for (i = 0; i < MEM_WORDS; i = i + 1) begin
            imem[i] = 32'h00000013; // addi x0, x0, 0
            dmem[i] = 32'h00000000;
        end

        imem[0] = 32'h02A00093; // addi x1, x0, 42
        imem[1] = 32'h04000113; // addi x2, x0, 64
        imem[2] = 32'h00112023; // sw   x1, 0(x2)
        imem[3] = 32'h0000006F; // jal  x0, 0
    end

    // For this simple test memory, accept every request.
    assign instr_gnt = 1'b1;
    assign data_gnt  = 1'b1;

    // Instruction response: one cycle after a request.
    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni) begin
            instr_rvalid_q <= 1'b0;
            instr_rdata_q  <= 32'h00000013;
        end else begin
            instr_rvalid_q <= instr_req;

            if (instr_req) begin
                instr_rdata_q <= imem[instr_addr[9:2]];
            end
        end
    end

    assign instr_rvalid = instr_rvalid_q;
    assign instr_rdata  = instr_rdata_q;

    // Data memory response and byte-enabled writes.
    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni) begin
            data_rvalid_q <= 1'b0;
            data_rdata_q  <= 32'b0;
        end else begin
            data_rvalid_q <= data_req;

            if (data_req) begin
                data_rdata_q <= dmem[data_addr[9:2]];

                if (data_we) begin
                    for (b = 0; b < 4; b = b + 1) begin
                        if (data_be[b]) begin
                            dmem[data_addr[9:2]][8*b +: 8]
                                <= data_wdata[8*b +: 8];
                        end
                    end
                end
            end
        end
    end

    assign data_rvalid = data_rvalid_q;
    assign data_rdata  = data_rdata_q;

    // Observe data memory word 16 (byte address 64).
    assign result_o = dmem[16];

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
