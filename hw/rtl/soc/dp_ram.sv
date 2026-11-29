// RAM dual-port cho FPGA (BRAM)
// Cổng A: chỉ đọc (lấy lệnh) 
// Cổng B: đọc/ghi có byte-enable (dữ liệu)
module dp_ram #(
    parameter int    WORDS     = 8192,        // 8192 word = 32 KB
    parameter string INIT_FILE = ""           // file .mem nạp sẵn chương trình
) (
    input  logic                     clk_i,

    // Cổng A – lệnh
    input  logic                     a_en_i,      // có yêu cầu đọc
    input  logic [$clog2(WORDS)-1:0] a_addr_i,    // số thứ tự word (13 bit)
    output logic [31:0]              a_rdata_o,

    // Cổng B – dữ liệu
    input  logic                     b_en_i,      // có yêu cầu đọc/ghi
    input  logic [3:0]               b_we_i,      // ghi byte nào (0000 = chỉ đọc)
    input  logic [$clog2(WORDS)-1:0] b_addr_i,
    input  logic [31:0]              b_wdata_i,
    output logic [31:0]              b_rdata_o
);

    // Mảng nhớ: KHÔNG reset
    logic [31:0] mem [0:WORDS-1];

    // Nạp chương trình lúc bắt đầu (dùng được cả XSim lẫn bitstream)
    initial begin
        if (INIT_FILE != "") $readmemh(INIT_FILE, mem);
    end

    // Cổng A: đọc CÓ CLOCK, không reset 
    always_ff @(posedge clk_i) begin
        if (a_en_i)
            a_rdata_o <= mem[a_addr_i];
    end

    // Cổng B: ghi theo từng byte + đọc có clock
    always_ff @(posedge clk_i) begin
        if (b_en_i) begin
            for (int i = 0; i < 4; i++) begin
                if (b_we_i[i])
                    mem[b_addr_i][8*i +: 8] <= b_wdata_i[8*i +: 8];
            end
            b_rdata_o <= mem[b_addr_i];
        end
    end

endmodule