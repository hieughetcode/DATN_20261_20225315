// E2: N khối ascon_round nối tiếp, một lệnh làm được từ 1 đến N vòng (mạch tổ hợp).
// rounds_i = số vòng - 1. rc_i = hằng số của vòng ĐẦU; mỗi vòng sau giảm 0x0F (F0, E1, D2, ..., 4B).
module ascon_rounds #(
    parameter int unsigned N = 1
) (
    input  logic [4:0][63:0] s_i,
    input  logic [7:0]       rc_i,
    input  logic [2:0]       rounds_i,
    output logic [4:0][63:0] s_o
);

    logic [4:0][63:0] st [0:N];      // st[k] = trạng thái sau k vòng

    assign st[0] = s_i;

    for (genvar k = 0; k < N; k++) begin : gen_round
        ascon_round round_i (
            .s_i (st[k]),
            .c_i (rc_i - 8'(15 * k)),
            .s_o (st[k+1])
        );
    end

    // Lấy kết quả sau đúng số vòng lệnh yêu cầu. N = 1: không có mạch chọn.
    always_comb begin
        s_o = st[N];
        for (int k = 0; k < N - 1; k++)
            if (rounds_i == 3'(k)) s_o = st[k+1];
    end

endmodule
