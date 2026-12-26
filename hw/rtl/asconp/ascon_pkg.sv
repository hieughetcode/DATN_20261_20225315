// Cấu hình phần mở rộng của lệnh asconp. Đổi khi tổng hợp / mô phỏng bằng macro (không cần sửa file):
//   ASCON_CFG_ROUNDS = N : số vòng tối đa một lệnh làm được (E2), N = 1..8
//   ASCON_CFG_HAZARD = 1 : lõi tự dừng khi có xung đột dữ liệu với asconp (E1), 0 = lập trình viên tự tránh
// Mặc định (2, 1) = cấu hình CHÍNH N=2 + E1 (chốt 19/12). Bản tái hiện bài (1) = (1, 0).
`ifndef ASCON_CFG_ROUNDS
  `define ASCON_CFG_ROUNDS 2
`endif
`ifndef ASCON_CFG_HAZARD
  `define ASCON_CFG_HAZARD 1
`endif

package ascon_pkg;

  parameter int unsigned ASCON_ROUNDS = `ASCON_CFG_ROUNDS;
  parameter bit          ASCON_HAZARD = `ASCON_CFG_HAZARD;

  // Thanh ghi xi có thuộc trạng thái Ascon không? (x12-x17, x28-x31)
  // addr[5] = 1 là thanh ghi dấu phẩy động -> không thuộc.
  function automatic logic is_state_reg(input logic [5:0] addr);
    logic [31:0] mask;
    mask = 32'hF003_F000;
    return ~addr[5] & mask[addr[4:0]];
  endfunction

endpackage
