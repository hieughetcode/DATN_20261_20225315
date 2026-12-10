// 1 vòng Ascon-p, mạch tổ hợp s_o = round(s_i, c_i)
module ascon_round (
    input logic [4:0][63:0] s_i,    //State input gồm 5 lane 64 bit
    input logic [7:0] c_i,          // Hằng số vòng
    output logic [4:0][63:0] s_o    //state ra sau 1 vòng
);

    // Xoay sang phải 64 bit - ROTR
    function automatic logic [63:0] rotr(input logic [63:0] x, input int n);
        return (x >> n) | (x << (64 - n));
    endfunction

    logic [63:0] x0, x1, x2, x3, x4;    //5 lane xử lý
    logic [63:0] t0, t1, t2, t3, t4;    //Biến tạm cho pS

    always_comb begin
        // Lấy state vào
        x0 = s_i[0]; x1 = s_i[1]; x2 = s_i[2]; x3 = s_i[3]; x4 = s_i[4];

        // pC: xor hằng số vòng vào lane 2
        x2 = x2 ^ c_i;

        // pS - trộn đầu vào
        x0 = x0 ^ x4;
        x4 = x4 ^ x3;
        x2 = x2 ^ x1;
        
        //pS - temp value (not lane and next_lane)
        t0 = ~x0 & x1;
        t1 = ~x1 & x2;
        t2 = ~x2 & x3;
        t3 = ~x3 & x4;
        t4 = ~x4 & x0;

        //pS - trộn phi tuyến
        x0 = x0 ^ t1;
        x1 = x1 ^ t2;
        x2 = x2 ^ t3;
        x3 = x3 ^ t4;
        x4 = x4 ^ t0;

        //pS - trộn đầu ra
        x1 = x1 ^ x0;
        x0 = x0 ^ x4;
        x3 = x3 ^ x2;
        x2 = ~x2;

        //pL: Mỗi lane xor với 2 bản xoay chính nó -> khuếch tán
        x0 = x0 ^ rotr(x0, 19) ^ rotr(x0, 28);
        x1 = x1 ^ rotr(x1, 61) ^ rotr(x1, 39);
        x2 = x2 ^ rotr(x2, 1) ^ rotr(x2, 6);
        x3 = x3 ^ rotr(x3, 10) ^ rotr(x3, 17);
        x4 = x4 ^ rotr(x4, 7) ^ rotr(x4, 41);

        // Trả state ra
        s_o[0] = x0; s_o[1] = x1; s_o[2] = x2; s_o[3] = x3; s_o[4] = x4;
end

endmodule