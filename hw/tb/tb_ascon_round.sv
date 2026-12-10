`timescale 1ns/1ps
// Kiểm tra ascon_round: so với đáp án từ test/round_ref_pc.c_i

module tb_ascon_round;

    logic [4:0][63:0] s_i, s_o;
    logic [7:0] c_i;
    int err = 0;

    // Mạch cần kiểm tra
    ascon_round dut (.s_i(s_i), .c_i(c_i), .s_o(s_o));

    // Đáp án từ round_ref_pc.c (phần tử 0 = x0)
    logic [63:0] kq1  [5] = '{64'h6542B06EABD55B52, 64'h3631A1235DF002C3, 64'h3FFFFFFFFFFFFF74,
                              64'h3C38900488A461B3, 64'h1C1C1C1C1C1C1C1C};
    logic [63:0] kq12 [5] = '{64'hCDE34900CDFCE2C8, 64'h948CBA141A58C1CB, 64'h1FEC9B5DAE69B43A,
                              64'h620599FCD928DBAC, 64'h3D3290A90ED3B02F};

    initial begin
        // State initial: IV, K0, K1, N0, N1
        s_i[0] = 64'h00001000808C0001;
        s_i[1] = 64'h0706050403020100;
        s_i[2] = 64'h0F0E0D0C0B0A0908;
        s_i[3] = 64'h1716151413121110;
        s_i[4] = 64'h1F1E1D1C1B1A1918;

        // Lần 1: 1 vòng, hằng số F0
        c_i = 8'hF0;
        #1;                                   // chờ mạch tổ hợp tính xong
        for (int i = 0; i < 5; i++)
            if (s_o[i] !== kq1[i]) begin
                $display("SAI 1 vong x%0d: ra %h, dung %h", i, s_o[i], kq1[i]);
                err++;
            end

        // ---- Lần 2: thêm 11 vòng nữa (E1 ... 4B) ----
        for (int r = 1; r < 12; r++) begin
            s_i = s_o;                        // đầu ra vòng trước -> đầu vào vòng sau
            c_i = 8'hF0 - r * 8'h0F;
            #1;
        end

        for (int i = 0; i < 5; i++)
            if (s_o[i] !== kq12[i]) begin
                $display("SAI p12 x%0d: ra %h, dung %h", i, s_o[i], kq12[i]);
                err++;
            end

        if (err == 0) $display("PASS: ascon_round dung 1 vong + 12 vong");
        else          $display("FAIL: %0d lane sai", err);
        $finish;
    end
endmodule
