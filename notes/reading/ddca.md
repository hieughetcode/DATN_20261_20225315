# DDCA (Harris & Harris, bản RISC-V)

## Chương 6 – Kiến trúc tập lệnh (6.1–6.4)
- Tóm tắt (lời của mình):
  - 6.2.1: Instructions
    - Ví dụ: Lệnh cộng a = b + c được viết dưới lệnh hợp ngữ RISC-V: add a, b, c
      - Với add gọi là mnemonic, b và c gọi là toán tử nguồn và a gọi là toán tử đích
    - Với lệnh phức tạp hơn như a = b + c - d thì ta có lệnh hợp ngữ add t, b, c ; sub a, t, d
  - 6.2.2: Operands: Registers, Memory, and Constants
    - Trong ví dụ add a, b, c thì a, b, c gọi là operands nhưng máy tính lại sử dụng 1 và 0 chứ không phải tên biến, lệnh cần một địa chỉ vật lý cho dữ liệu nhị phân. Máy tính sử dụng địa chỉ để lưu toán tử để mà tối ưu tốc độ và khả năng truy cập. Các dữ liệu bắt buộc được truy cập từ bộ nhớ, thứ mà rất rộng nhưung chậm. RISC-V được gọi là kiến trúc 32 bit vì nó hoạt động trên 32bit dữ liệu
    - Registers
      - Lệnh cần truy cập toán tử nhanh để mà thực thi thật nhanh nhưng toán tử lưu trong bộ nhớ và cần thời gian dài để lấy ra. RISC-V có 32 thanh ghi, gọi là tập thanh ghi, lưu trữ trong một "multiported memory" gọi là register file. Càng its thanh ghi thì truy cập càng nhanh dẫn tới "Design Principle 3: Smaller is faster"
      - Ví dụ cho thanh ghi toán tử: a = b + c thì sang hợp ngữ RISC-V : add s0, s1, s2 với s0 = a, s1 = b, s2 = c
      - Ví dụ cho thanh ghi tạm thời: a = b + c - a thì sang hợp ngữ RISC-V:
        #s0 = a, s1 = b, s2 = c, s3 = d, t0 = t
         add t0, s1, s2 #t = b + c
         sub s0, t0, s3 #a = t - d
      - Tập thanh ghi:
          | Name  | Register Number | Use                          |
          | ----- | --------------- | ---------------------------- |
          | zero  | x0              | Constant value 0             |
          | ra    | x1              | Return address               |
          | sp    | x2              | Stack pointer                |
          | gp    | x3              | global pointer               |
          | tp    | x4              | thread pointer               |
          | t0-2  | x5-7            | Temporary registers          |
          | s0/fp | x8              | Saved register/Frame pointer |
          | s1    | x9              | Saved register               |
          | a0-1  | x10-11          | Func arguments/Return value  |
          | a2-7  | x12-17          | Func arguments               |
          | s2-11 | x18-27          | Saved registers              |
          | t3-6  | x28-31          | Temporary registers          |
        - Ví dụ:
          a = a + 4
          b = a - 12
          #s0 = a, s1 = b
          addi s0, s0, 4
          addi s1, s0, -12
        - Để tạo một hằng số lớn hơn, ta gọi lệnh load upper immediate (lui) như là một lệnh gán addi giá trị với hằng số, lệnh lui cho 20 bit giá trị ^^. Ví dụ dưới đây mô tả cách gán giá trị lớn bằng cách sử dụng lui cho 20 bit trước, còn addi cho các bit sau
          - Ví dụ: int a = 0xABCDE123
                   lui s2, 0xABCDE
                   addi s2, s2, 0x123
          - Ví dụ 32-bit constant with a one in bit 11
                  int a = 0xFEEDA987
                  lui s2, 0xFEEDB #s2 = 0xFEEDB00
                  addi s2, s2, -1657 #s2 = 0xFEEDA987
          - Note: Rõ ràng addi áp dụng cho giá trị có dấu, khi viết 0x987 vô addi thì addi coi 12 bit có dấu, mà 0x987 có bit đầu là 1 nên addi sẽ mở rộng 32 bit đưa toàn bộ 1 ra trước, dẫn tới viết giá trị 0xFFFFF987 (-1657). Lúc này để xử lý thì lệnh lui ta sẽ thêm 1 vào đuôi rồi mới sử dụng addi
      - Memory
        - Nếu thanh ghi chỉ có thể lưu trữ với toán tử và ta sẽ lưu chương trình cơ bản với không quá 32 biến. Tuy nhiên, dữ liệu cũng lưu trong bộ nhớ. Register thì nhỏ và nhanh, bộ nhớ thì rộng và chậm. Với lý do này thì các biến hay dùng sẽ lưu vào thanh ghi. Trong RISC-V, dữ liệu trong bộ nhớ phải di chuyển vào thanh ghi trước khi chúng được thực hiện. Sử dụng kết hợp giữa thanh ghi + bộ nhớ, một chương trình có thể truy cập một lượng lớn data một cách nhanh chóng. Bộ nhớ được tổ chức là một mảng data words. RV32I RISC-V sử dụng 32-bit địa chỉ bộ nhớ và 32-bit dữ liệu
        - Byte ý nghĩa nhất (MSB) nằm ở bên trái và Byte ít ý nghĩa nhất nằm bên phải (LSB). Sự sắp xếp byte trên một từ (word) được thảo luận trong Section 6.6.1. Cả 32-bit địa chỉ và giá trị được thể hiện trong 6.1(b) được viết dưới cơ số 16.
        - Lệnh load word (lw) đọc word từ bộ nhớ tới register.
          - Ví dụ:
            a = mem[2]
            #s7 = a
            lw s7, 8(zero) #s7= data at memory address (zero + 8)
        - Lệnh store word (sw) viết word từ thanh ghi tới bộ nhớ
          - Ví dụ:
            mem[5] = 42
            addi t3, zero, 42
            sw t3, 20(zero) #data value at memory address 20 = 42
  - 6.3 Programming
    - 6.3.1 Program Flow
      - Tương tự data, lệnh được lưu trong bộ nhớ. Với lệnh là 32 bit độ dài, chúng ta sẽ thảo luận trong Section 6.4, với các lệnh địa chỉ tăng 4. Ví dụ:
        | Memory address | Instruction     |
        | -------------- | --------------- |
        | 0x538          | addi s1, s2, s3 |
        | 0x53C          | lw t2, 8(s1)    |
        | 0x540          | sw s3, 3(t6)    |
      - Bộ đếm chương trình (PC) sẽ giữ lệnh hiện tại. PC giữ địa chỉ bộ nhớ chương trình hiện tại và tăng 4 sau mỗi lệnh được hoàn thành nên bộ xử lý có thể đọc và fetch tới lệnh tiếp theo từ bộ nhớ. Ví dụ, khi addi được xử lý, PC là 0x538. Sau khi addi hoàn thành, PC tăng 4 tới 0x53C và thực hiện lệnh lw
    - 6.3.2 Logical, Shift, and Multiply Instructions
      - Lệnh RISC-V logic gồm and, or và xor
        - Lệnh and phù hợp cho xóa:
          Ví dụ: andi s6, s0, 0xFF7 cho việc xóa bit 3 do mở rộng imm được 1111 1111 1111 1111 1111 1111 1111 0111 sẽ and với giá trị thanh ghi s0
        - Lệnh or phù hợp cho việc bật bit lên 1 hoặc ghép 2 mảnh
          Ví dụ: ori s7, s0, 0x020 cho việc bật bit 5 lên 1, mở rộng imm được 0000 0000 0000 0000 0000 0000 0010 0000 và sẽ or với giá trị thanh ghi s0
                 ghép 0x3214B000 với 0x00000987 bằng or
        - Lệnh xor phù hợp cho việc lật bit và thay thế cho NOT
          Ví dụ: xori s8, s1, -1: -1 = 0xFFFFFFFF -> đảo toàn bộ 32 bit của giá trị thanh ghi s1 (tức NOT)
      - Lệnh RISC-V dịch bit: sll, srl, sra
        - sll: dịch trái N bit -> nhân 2^N
        - srl: dịch phải N bit -> chia 2^N (giữ dấu)
        - sra: dịch phải N bit với số có dấu -> chia 2^N (giữ nguyên dấu âm)
          Ví dụ: s5 = 1111 1111 0001 1100 0001 0000 1110 0111
          slli t0, s5, 7 (dịch trái 7 bit): 1000 1110 0000 1000 0111 0011 1000 0000
          srli s1, s5, 17 (dịch phải 17 bit): 0000 0000 0000 0000 0111 1111 1000 1110
          srai t2, s5, 3 (dịch phải 3 bit và vẫn giữ nguyên dấu là 1): ___1 1111 1110 0011 1000 0010 0001 1100 - note: ___ thay thành 1
      - Lệnh RISC-V cho phép nhân: mulh, mulhsu, mulhu
        - Nhân 2 số 32 bit thì có thể dẫn tới giá trị 64 bit, mà một thanh ghi chỉ chứa 32 bit. Vì vậy RISC-V chia thành 2 nửa và ghi vào kết quả
          - mul: lấy 32 bit thấp -> không phân biệt dấu
          - mulh: lấy 32 bit cao ->  có dấu x có dấu
          - mulhu: lấy 32 bit cao -> không dấu x không dấu
          - mulhsu: lấy 32 bit cao -> có dấu x không dấu
        - Lưu ý là nửa cao luôn phải lấy dấu, nửa thấp thì không cần tại kết quả nhân giống nhau cho cả phạm trù có/không dấu
        - Muốn lưu kết quả -> sử dụng lệnh sau (ví dụ):
          mulh t1, s3, s5
          mul t2, s3, s5
    - 6.3.3 Branching
      - Các lệnh beq (branch if equal), bne (branch if not equal), bge (branch if greater than or equal to)...

        Ví dụ: Conditional branching using beq
          addi s0, zero, 4 #s0 = 0 + 4 = 4
          addi s1, zero, 1 #s1 = 0 + 1 = 1
          slli s1, s1, 2 #s1 = 1 << 2 = 4
          beq s0, s1, target #s0 == s1, so branch is taken
          addi s1, s1, 1 # not executed
          sub s1, s1, s0 # not executed
        target: #lable
          add s1, s1, s0 #s1 = 4 + 4 = 8

        Ví dụ: Conditional branching using bne
          addi s0, zero, 4
          addi s1, zero, 1
          slli s1, s1, 2
          bne s0, s1, target #branch not taken
          addi s1, s1, 1 #s1 = 4 + 1 = 5
          sub s1, s1, s0 #s1 = 5 - 4 = 1
        target:
          add s1, s1, s0

      - Lệnh jump: nhảy tới một label
        Ví dụ:
          j target        # jump to target
          sra1 s1, s1, 2  # not executed
          addi s1, s1, 1  # not executed
          sub s1, s1, s0  # not executed
        target:
          add s1, s1, s0  # s1 = s1 + s0
    - 6.3.4 Conditional Statement
      - If statement
        Ví dụ:
          if(appples == oranges)
            f = g + h;
          apples = oranges - h;

          #s0 = apples, s1 = oranges
          #s2 = f, s3 = g, s4 = h
            bne s0, s1, L1 #skip if apples != orange
            add s2, s3, s4 #f = g + h
          L1: sub s0, s1, s4 #apples = orange - h
      
      - If/Else Statement
        Ví dụ:
          if(apples == oranges)
            f = g + h;
          else
            apples = oranges - h;
        
        bne s0, s1, L1 #skip if apples != orange
        add s2, s3, s4 # xử lý bên trong if
        j L2 # bỏ qua L1 và chạy L2
        L1: sub s0, s1, s4
        L2:

      - Switch/Case Statement
        Ví dụ:
          switch (button) {
              case 1: amt = 20;
              break;
              case 2: amt = 50;
              break;
              case 3: amt = 100;
              break;
              default: amt = 0;
          }
          
          #s0 = button, s1 = amt

          case1:
            addi t0, zero, 1 #t0 = 1
            bne s0, t0, case2 # button == 1 thì sẽ nhảy vào case 2
            addi s1, zero, 20 # thực hiện lệnh trong case1
            j done
          case2:
            addi t0, zero, 2 
            bne s0, t0, case3 # button == 2 thì sẽ nhảy vào case 3
            addi s1, zero, 50 # thực hiện lệnh trong case2
            j done
          ...
          default:
            add s1, zero, zero
          done:
    - 6.3.5 Getting Loopy
      - While loop
        Ví dụ: Tìm x sao cho 2^x = 128

        int pow = 1;
        int x = 0;

        while(pow != 128){
          pow = pow * 2;
          x = x + 1;
        }

        #s0 = pow, s1 = x
          addi s0, zero, 1
          add s1, zero, zero

          addi t0, zero, 128
          while: beq s0, t0, done # nếu pow mà bằng 128 thì out ra khỏi while -> về lable done
                 slli s0, s0, 1
                 addi s1, s1, 1
                 j while
          done: 

      - Do/while loop
        Ví dụ: Tìm x sao cho 2^x = 128
          int pow = 1;
          int x = 0;

          do{
            pow = pow * 2;
            x = x + 1;
          } while(pow != 128);

          addi s0, zero, 1
          add s1, zero, zero

          addi t0, zero, 128
        while: slli s0, s0, 1
               addi s1, s1, 1
               bne s0, t0, while
        done:

      - For loop:
          int sum = 0;
          int i;

          for(int i = 0; i < 10; i++){
            sum = sum + i;
          }

          #s0 = i, s1 = sum
            addi s1, zero, zero
            addi s0, zero, zero
            addi t0, zero, 10
        for: bge s0, t0, done
             add s1, s1, s0
             addi s0, s0, 1
             j for
        done: 
    - 6.3.6 Arrays
      - Bản chất của mảng bao gồm index, length và khi được lưu vào bộ nhớ thì sẽ chiếm 1 dải địa chỉ nhất định
        - Ví dụ:
            int i;
            int scores[200];

            for(int i = 0; i < 200; i++){
              scores[i] = scores[i] + 10;
            }

            #s0 = scores base address, s1 = i
            addi s1, zero, 0
            addi t2, zero, 200

            for:
              bge s1, t2, done # nếu i >= 200 thì out ra vòng for
              slli t0, s1, 2 # t0 = i * 4
              add t0, t0, s0 # địa chỉ của scores[i]
              lw t1, 0(t0) # t1 = scores[i] (lấy giá trị từ memory ra   thanh ghi)
              addi t1, t1, 10 # t1 = scores[i] + 10
             sw t1, 0(t0) # scores[i] = t1 (trả giá trị mới từ thanh ghi về memory)
              addi s1, s1, 1 # i++
              j for
            done:
      - Bytes and Characters
        - Lệnh load byte và load byte unsigned (lb và lbu) và store byte (sb)
        - String: "Hello!" (0x48 65 6C 6C 6F 21 00) được lưu vào bộ nhớ sẽ gồm 7 byte và mở rộng từ địa chỉ 0x1522FFF0 cho tới 0x1522FFF6. Ký tự đầu tiên 'H' sẽ được lưu vào địa chỉ thấp nhất 0x1522FFF0
        - Sử dụng lb và sb để truy cập vào mảng ký tự
          - Ví dụ:
            int i;
            for(int i = 0; i < 10; i++){
              chararray[i] = chararrray[i] - 32;
            }

            #s0 = base address of chararray, s1 = i

            addi s1, zero, 0
            addi t3, zero, 10
      for:  bge s1, t3, done #i >= 10 thì out ra
            add t4, s0, s1 # t4 = địa chỉ chararray[i]
            lb t5, 0(t4) #t5 = chararray[i]
            addi t5, t5, -32 # t5 = chararray[i] - 32
            sb t5, 0(t4)
            addi s1, s1, 1
            j for
      done: 
    - 6.3.7 Function Calls
      - Function Calls and Return
        - RISC-V sử dụng jump and link struction (jal) để gọi 1 hàm và jump register instruction (jr) để trả về từ 1 hàm
          - Ví dụ:
              int main(){
                simple();
                ...
              }
             void simple(){
                return;
             }

            0x00000300 main: jal simple
            0x00000304 ...
            ...        ...


            0x0000051c simple: jr ra #return

          Note: jal simple (hoặc jal ra, simple) thực hiện 2 việc: đầu tiên là lưu địa chỉ 0x00000304 vào ra (return register address) sau đó là nhảy tới lable simple. jr ra sẽ nhảy về địa chỉ 0x00000304 á
        - Trong RISC-V thì hàm sử dụng a0 -> a7 để lưu trữ tham số đầu vào và a0 là giá trị trả về.
          - Ví dụ:
              int main(){
                int y;
                ...        
              y = diffofsums(2, 3, 4, 5);
              ...
              }
              int diffofsums(int f, int g, int h, int i){
                int result;
                result = (f + g) - (h + i);
                return result;
              }

              #s7 = y
              main:
                ...
                addi a0, zero, 2
                addi a1, zero, 3
                addi a2, zero, 4
                addi a3, zero, 5
                jal diffofsums
                add s7, a0, zero
                ...
              #s3 = result
              diffofsums:
                add t0, a0, a1
                add t1, a2, a3
                sub s3, t0, t1
                add a0, s3, zero
                jr ra
      - Stack
        - Là bộ nhớ sử dụng lưu thông tin tạm thời, trước khi giải thích cách hàm sử dụng stack thì sẽ giải thích cách stack hoạt động
        - LIFO (last in first out)
        - Con trỏ stack bắt đầu ở địa chỉ cao rồi giảm dần khi cần thêm chỗ
        - Công dụng quan trọng của Stack là cất và khôi phục các thanh ghi mà hàm cần đến
        - Note: Một hàm không được gây ảnh hưởng tới các thanh ghi bên ngoài. với hàm diffofsums ở trên vi phạm ở việc làm thay đổi t0, t1, s3. Nếu hàm main sử dụng 3 thanh ghi trên trước khi gọi diffofsums thì chương trình sẽ bị hỏng
        - Để giải quyết, một hàm sẽ lưu thanh ghi trên stack trước khi thay đổi và trả lại trước khi trả về
          - Bước 1: Tạo không gian stack để lưu trữ 1 hoặc nhiều thanh ghi
          - Bước 2: Lưu giá trị của thanh ghi trên stack
          - Bước 3: Xử lý hàm
          - Bước 4: Trả lại giá trị ban đầu của thanh ghi trong stack
          - Bước 5: Trả lại không gian trên stack

          Ví dụ (vẫn là hàm diffosums)
          int diffofsums(int f, int g, int h, int i){
            int result;
            result = (f + g) - (h + i);
            return result;
          }

          #s3 = result
          diffofsums:
              addi sp, sp, -12  #make space on stack
                                #store 3 registers
              sw s3, 8(sp)      
              sw t0, 4(sp)
              sw t1, 0(sp)
              add t0, a0, a1    #t0 = f + g
              add t1, a2, a3    #t1 = h + i
              sub s3, t0, t1    #s3 = (f + g) - (h + i)
              add a0, s3, zero  #put return value in a0
              lw s3, 8(sp)
              lw t0, 4(sp)
              lw t1, 0(sp)
              addi sp, sp, 12
              jr ra
      - Preverse Registers
        - Ví dụ trên cho thấy việc nỗ lực save và restore các thanh ghi là phí công. Để tránh việc đó xảy ra thì RISC-V chia thanh ghi thành 2 loại là bảo tồn và phi bảo tồn. Preserved Reg bắt buộc có giá trị giống nhau từ khi bắt đầu và kết thúc hàm - s0 tới s11 (hence their name, saved), sp, ra. Non-preserved Reg gồm t0-t6, a0-a7, arguments reg. Một hàm có thể thay đổi non-pre tùy ý nhưng bắt buộc phải Save-Restore pre-reg
        - Ví dụ dưới đây sẽ gọn nhẹ hơn:

            #s3 = result
            diffofsums:
                addi sp, sp, -4
                sw s3, 0(sp)
                add t0, a0, a1
                add t1, a2, a3
                sub s3, t0, t1
                add a0, s3, zero
                lw s3, 0(sp)
                addi sp, sp, 4
                jr ra
        - Hãy nhìn cách tối ưu hoàn chỉnh cho hàm diffofsums sử dụng non-pre reg:
          diffofsums:
            add t0, a0, a1
            add t1, a2, a3
            sub a0, t0, t1
            jr ra
      - Nonleaf Function Calls
        - Một hàm mà không gọi 1 hàm khác gọi là hàm lá, diffofsums là ví dụ. Hàm không lá là hàm phức tạp hơn bởi chúng cần lưu các non-pre Reg trên stack trước khi chúng gọi hàm khác và cuối cùng trả lại Reg. Đặc biệt, chúng phải theo các luật sau:
          - Caller save rule: Trước khi gọi hàm, lời gọi hàm cần lưu tất cả non-pre Reg cần thiết. Sau khi gọi hàm thì cần restore lại trước khi sử dụng
          - Callee save rule: Trước khi lời gọi hàm ảnh hưởng tới bất kỳ Pre-reg thì cần save pre-reg. Trước khi trả về thì phải restore
        - Ví dụ:

          int f1(int a, int b){
            int i, x;
            x = (a + b) * (a - b);
            for(int i = 0; i < a; i++){
              x = x + f2(b + i);
            }
            return x;
          }

          int f2(int p){
            int r;
            r = p + 5;
            return r + p;
          }

          #a0 = a, a1 = b, s4 = i, s5 = x
          f1:
            addi sp, sp, -12 #Make space
            sw ra, 8(sp)  #Save Pre Reg
            sw s4, -4(sp)
            sw s5, 0(sp)
            add s5, a0, a1 # x = a + b
            sub t3, a0, a1 #temp = a - b
            mul s5, s5, t3 # x = x * temp
            addi s4, zero, 0 # i = 0
          for:
            bge s4, a0, return # nếu i >= a thì out vòng for
            addi sp, sp, -8 #Make space
            sw a0, 4(sp)  #save Non-pre Reg
            sw a1, 0(sp)
            add a0, a1, s4
            jal f2
            add s5, s5, a0
            lw a0, 4(sp)  #restore Non-pre Reg
            lw a1, 0(sp)
            addi sp, sp, 8
            addi s4, s4, 1
            j for
          return:
            add a0, zero, s5
            lw ra, 8(sp)
            lw s4, 4(sp)
            lw s5, 0(sp)
            addi sp, sp, 12
            jr ra
          #a0 = p, s4 = r
          f2:
            addi sp, sp, -4
            sw s4, 0(sp)
            addi s4, a0, 5
            add a0, s4, a0
            lw s4, 0(sp)
            addi sp, sp, 4
            jr ra

  - 6.4 Machine Language
    - Mã hợp ngữ thì thuận tiện với chúng ta nhưng mạch số thì chỉ hiểu 1 và 0. Một chương trình hợp ngữ cần dịch sang mã máy. Mặc dù một số lệnh không yêu cầu 32 bit mã hóa nhưng các lệnh tùy ý thì sẽ phức tạp. Sự đơn giản sẽ đưa tới một format nhưng quá hà khắc. Tuy nhiên, vấn đề này đưa ta tới một nguyên tắc cuối cùng:
      - Design Principle 4: Good design demands good compromises
    - RISC-V đưa ra 4 loại lệnh: R-type, I-type, S/B type và U/J type.
    - 6.4.1 R-type
      - Là lệnh gồm 3 toán tử thanh ghi
          | funct7    | rs2     | rs1     | funct3   | rd      | op        |
          | --------- | ------- | ------- | -------- | ------- | --------- |
          | 31     25 | 24   20 | 19   15 | 14    12 | 11    7 | 6       0 |

      - Ví dụ:
        add s2, s3, s4
        add x18, x19, x20 
        | funct7 | rs2 | rs1 | funct3 | rd  | op  |
        | ------ | --- | --- | ------ | --- | --- |
        | 0      | 20  | 19  | 0      | 18  | 51  |
        0x01498933

        sub t0, t1, t2
        sub x5, x6, x7
        | funct7 | rs2 | rs1 | funct3 | rd  | op  |
        | ------ | --- | --- | ------ | --- | --- |
        | 32     | 7   | 6   | 0      | 5   | 51  |
        0x407302B3

      - Note: funct7 + funct3 + op = bit điều khiển -> để máy nhận biết sẽ làm gì
      - Note: Mọi lệnh loại R thì chung op nhưng sẽ khác funct7 và funct3
    - 6.4.2 I-Type
      - I/type: là lệnh sử dụng hai toán tử Register và một toán tử hằng. Các lệnh loại I gồm addi, andi, ori, xori, loads (lw, lh, lb, lhu và lbu), and register jumps (jalr)
      - Khung bit I-type:
          | imm       | rs1     | funct3 | rd      | op     |
          | --------- | ------- | ------ | ------- | ------ |
          | 31     20 | 19   15 | 14  12 | 11    7 | 6    0 |
      
      - Ví dụ:
        addi s0, s1, 12
        addi x8, x9, 12
          | imm | rs1 | funct3 | rd  | op  |
          | --- | --- | ------ | --- | --- |
          | 12  | 9   | 0      | 8   | 19  |

        lw t2, -6(s3)
        lw x7, -6(x19)
          | imm | rs1 | funct3 | rd  | op  |
          | --- | --- | ------ | --- | --- |
          | -6  | 19  | 2      | 7   | 3   |
      
  
    - 6.4.3 S/B-Type
      - Giống loại I, S/B sử dụng 2 toán tử thanh ghi và một toán tử hằng. Tuy nhiên, cả 2 toán tử thanh ghi là nguồn trong khi với I thì chỉ có 1.
      - Với loại S-type:
          | imm       | rs2     | rs1    | funct3   | imm     | op      |
          | --------- | ------- | ------ | -------- | ------- | ------- |
          | 31     25 | 24   20 | 19  15 | 14    12 | 11    7 | 6     0 |
      - Với loại B-type:
          | imm       | rs2     | rs1    | funct3   | imm     | op      |
          | --------- | ------- | ------ | -------- | ------- | ------- |
          | 31     25 | 24   20 | 19  15 | 14    12 | 11    7 | 6     0 |
      - Note: Loại B-type cần biết địa chỉ của Label để tính xem đã nhảy bao nhiêu bytes
      - Note: Loạii S-type với offset cần biểu diễn dạng 12 bit
      - Ví dụ:
          sw t2, -6(s3)
          sw x7, -6(x19)
          offset: -6 biểu diễn 12 bit -> 1111 1111 1010
          
          | imm      | rs2 | rs1 | funct3 | imm   | op  |
          | -------- | --- | --- | ------ | ----- | --- |
          | 1111 111 | 7   | 19  | 2      | 11010 | 35  |

          #Address #RISC-V Assembly
          0x70     beq s0, t5, L1
          ...
          ...
          0x80  L1: addi s1, s1, -15

          Imm: 0x80 - 0x70 = 0x10 = 16 mở rộng 12 bit -> 0000 0001 0000
          | imm      | rs2 | rs1 | funct3 | imm   | op  |
          | -------- | --- | --- | ------ | ----- | --- |
          | 0000 000 | 30  | 8   | 0      | 10000 | 99  |
    - 6.4.4 U/J-Type
      - Upper immediate/jump instruction có một toán tử register đến và 20 bit hằng. Như các format thì U/J có 7-bit opcode
  
      | imm                  | rd       | op       |
      | -------------------- | -------- | -------- |
      | 31                12 | 11     7 | 6      0 |
      
      - Ví dụ:
        lui s5, 0x8CDEF
        | imm     | rd  | op  |
        | ------- | --- | --- |
        | 0x8CDEF | 21  | 55  |
        -> 1000 1100 1101 1110 1111 1010 1011 0111 -> 0x8CDEFAB7 

      - Ví dụ cho lệnh jal
      - Note: Lấy địa chỉ label - Địa chỉ lệnh jal = imm rồi mã thành 12 bit
    - 6.4.5 Immediate Encoding
      - 
    - 6.4.6 Addressing Model


- Bài tập mã hoá tay:
  | Lệnh                           | imm | rs1 | funct3 | rd  | opcode | Hex tính tay | Hex objdump |
  | ------------------------------ | --- | --- | ------ | --- | ------ | ------------ | ----------- |
  | addi x5, x0, 42                | 42  | 0   | 0      | 5   | 19     | 0x2A00293    | 0x2a00293   |
  | .insn i 0x0B, 3, x0, x0, 0x0F0 | 240 | 0   | 3      | 0   | 11     | 0xF00300B    | 0x0F00300B  |
- Chưa hiểu: …

## Chương 7 – Microarchitecture
- 7.1 Introduction
  - Trong chương này, mình sẽ học cách kết nối một bộ vi xử lý. Ngoài ra, mình sẽ ghép được 3 version, mỗi version sẽ có sự đánh đổi giữa hiệu năng, chi phí và độ phức tạp
  - Tại chương này, bạn sẽ học được cách thiết kế kết hợp và logic hàm cũng như đặc tính thời gian. Bạn sẽ quen thuộc với mạch số và bộ nhớ. Bạn cũng sẽ học về kiến trúc RISC-V với góc nhìn programmer với Register, Instructions và Memory
  - Chương này sẽ gồm vi kiến trúc - nơi kết nối giữa logic và kiến trúc. Kiến trúc là một sự sắp xếp đặc biệt của Register, ALU, máy trạng thái FSM, memory và các khối logic khác cần thiết. Một kiến trúc có nhiều vi kiến trúc khác nhau, tùy thuộc vào khác biệt trong sự đánh đổi giữa hiệu năng, chi phí và độ phức tạp. Chúng đều chạy 1 chương trình cụ thể nhưng cách thiết kế thì nhiều vô kể. Chúng ta thiết kế ba loại vi kiến trúc khác nhau và đánh giá trade-off
    - 7.1.1 Architecture State and Instruction Set
      - Trạng thái kiến trúc của vxl RISC-V gồm bộ đếm chương trình và 32-bit thanh ghi. Mọi vi kiến trúc RISC-V đều bao gồm tất cả trạng thái đó. Dựa vào trạng thái hiện tại, vi xử lý chạy một lệnh với một tập dữ liệu để tạo ra một trạng thái kiến trúc mới. Một vài kiến trúc bao gồm thêm nonarchitecture state để có thể đơn giản hóa logic và cải thiện hiệu năng
      - Để dễ hiểu về vi kiến trúc, chúng ta ssex tập trung vào nhóm lệnh RISC-V:
        - R-type: add, sub, and, or, slt
        - Memory: lw, sw
        - Branches: beq
    - 7.1.2 Design Process
      - Chúng ta chia kiến trúc thành 2 phần tương tác: data-path và control unit. Đường dữ liệu vận hành trên từ dữ liệu. Nó bao gồm bộ nhớ, thanh ghi, bộ tính toán logic và multiplexers
      - RISC-V sử dụng 32 bit đường dữ liệu. Bộ điều khiển nhận được lệnh hiện tại từ datapath và nói với datapath cách để thực thi lệnh. Đặc biệt, bộ điều khiển cung cấp bộ chọn multiplexer, bật thanh ghi và tín hiệu viết vào bộ nhớ để điều khiển hoạt động của datapath
      - Một cách để thiết kế một hệ thống phức tạp và bắt đầu với hardware bao gồm các trạng thái thành phần. Chúng bao gồm bộ nhớ và trạng thái kiến trúc (Program counter và Thanh ghi). Sau đó thêm các khối kết hợp logic giữa các thành phần trạng thái để tính toán trạng thái mới dựa vào trạng thái ban đầu. Lệnh được đọc trên 1 phần bộ nhớ; Lấy/Lưu trữ lệnh sau đó Đọc/Ghi dữ liệu trên các phần bộ nhớ.
      - Ở trong chương này, bus data sẽ là 32-bit. Đường trung bình sẽ tính toán bus hẹp hơn, bao gồm 5 bit địa chỉ trên file thanh ghi. Thanh ghi thường có một đầu vào reset để đưa nó một trạng thái đã biết để khởi tạo, nhưng reset không được hiện để reduce clutter
      - The program counter (PC) points trỏ tới lệnh hiện tại, input của nó - PCNexts, thể hiện địa chỉ của lệnh tiếp theo
      - The instruction memory có một cổng đọc. Nó tốn 1 lệnh địa chỉ 32 bit đầu vào, A, và đọc 32-bit data (ins) từ địa chỉ trên cổng đọc đầu ra, RD
      - 32-element x 32-bit Tập thanh ghi giữ các thanh ghi từ x0-x31. Đọc A1, A2 (chọn 1 trong 32 loại thanh ghi), giá trị đọc ra tại RD1, RD2. Cổng ghi, port 3, cần 5 bit địa chỉ đầu vào và 32-bit data input (WD3). WE3; và một đồng hồ. Nếu WE3=1 thì sẽ ghi dữ liệu vào thanh ghi A3 tại sườn lên của Clock
      - Bộ nhớ dữ liệu có 1 cổng đọc ghi, khi WE = 1 thì sẽ ghi WD vào địa chỉ port A, ngược lại thì sẽ lấy data từ địa chỉ port A đưa ra RD
      - Quy tắc quan trọng: Đọc thì ngay tức thì, ghi thì cần Clock:
        - Đọc là mạch tổ hợp: đổi địa chỉ thì dữ liệu mới tự hiện ra sau một khoảng trễ
        - Ghi xảy ra trên sườn lên của Clock. Vì vậy CPU thay đổi trạng thái ở sườn, dễ kiểm soát
      - Địa chỉ, dữ liệu, WE phải ổn định trước sườn clock một chút (Setup) và giữ nguyên sau sườn clock một chút (Hold)
- 7.2 Performance analysis
  - Cách đo hiệu năng duy nhất không có mánh khóe là đo thời gian thực thi của chương trình mà mình quan tâm. Máy nào chạy nhanh nhất thì hiệu năng cao nhất. Lựa chọn tốt thứ hai là đo tổng thời gian thực thi của một tập hợp chương trình bạn định chạy. Cách này có thể cần thiết nếu chưa viết chương trình, hoặc nếu người đo không có chương trình của bạn. Những tập chương trình như vậy gọi là Benchmark (bộ chương trình đánh giá), và thời gian thực thi của chúng thương được công bố để cho thấy phần nào của một bộ xử lý hoạt động tốt đến đâu
  - Dhrystone, CoreMark SPEC là 3 benchmark phổ biến. 2 cái đầu là tổng hợp, ghép từ đoạn chương trình thường gặp. Cái đầu thì dùng cho xử lý nhúng, code của nó thì không đại diện chương trình ngoài đời lắm. Coremark thì cải tiến hơn gồm phép nhân ma trận, danh sách liên kết, máy trạng thái, CRC... Cả 2 đều < 16KB và không gây áp lực đến bộ nhớ đệm lệnh
  - BenchMark SPECspeed 2017 Integer gồm các chương trình thật, như x264 nén video, deepsjeng, omnetpp và gcc. Benchmark này dùng rộng rãi cho bộ xử lý hiệu năng cao, vì nó gây áp lực lên toàn bộ hệ thống một cách sát và thực tế
  - Phương trình cho thấy thời gian thực thi của chương trình:
        Thời gian thực thi = (số lệnh) x (số chu kỳ/lệnh) x (số giây/chu kỳ)

    - Số lệnh phụ thuộc vào kiến trúc bộ xử lý. Một số kiến trúc làm được nhiều việc hơn trong mỗi lệnh, làm giảm số lệnh chương trình. Tuy nhiên có thể chạy chậm hơn trên phần cứng và dựa trên sự khéo léo của lập trình viên. Ta giả sử cùng chạy trên 1 bộ vxl RISC-V nên số lệnh là cố định
    - Số chu kỳ/lệnh - CPI là số chu kỳ cần để thực hiện 1 lệnh trung bình. Nó là nghịch đảo của thông lượng (số lệnh/chu kỳ). Các vi kiến trúc khác nhau có CPI khác nhau. Trong chương này, ta giả sử hệ thống bộ nhớ là lý tưởng, không ảnh hưởng tới CPI.
    - Số giây trên mỗi chu kỳ gọi là Tc. Chu kỳ clock quyết định bởi đường găng (critical path) qua mạch logic trong bộ xử lý.
    - Thách thức: Chọn thiết kế để giảm thời gian thực thi xuống thấp nhất, đồng thời thỏa mãn ràng buọc chi phí/công xuất tiêu thụ.
- 7.3 Single-cycle processor
  - Với lệnh lw thì quy trình diễn ra như sau:
      B1: PC chứa địa chỉ --connect--> đầu vào (A) khối bộ nhớ lệnh --fetch/output--> 32bit Lệnh  
      B2: Với lệnh lw thì sẽ đọc thanh ghi nguồn đã được fetch, cụ thể Instr[19:15] --connect--> A1 address input của RegisterFile ---output--> địa chỉ bộ nhớ toán tử nguồn
      B3: Offset là Imm 12 bit --input--> Bộ Extend --output--> 32-bit
      B4: Bộ ALU cộng địa chỉ nguồn với offset thu được địa chỉ đích
      B5: Địa chỉ đích ---input---> Cổng A của Data Memory --output--> Data --input/write--> Destination Register tại cuối chu kỳ
      B6: PCNext = PC + 4 và tiếp tục thực hiện
  - Với lệnh sw thì quy trình diễn ra như sau:
      - Note: Riêng với sw thì còn đọc thêm thanh ghi thứ 2 từ RegFile và ghi nội dung nó vào bộ dữ liệu
      B1: Giống lw
      B2: Giống lw
      B3: Riêng khối Extend thì sẽ đọc Ins[31:7] và thêm 1 khối điều khiển ImmSrc, với ImmSrc = 0 thì sẽ là lệnh lw, ImmSrc = 1 thì sẽ là sw
      B4: Trường rs2 được nối vào A2 và nội dung được đọc --output--> RD2 và RD2 --connect--> đầu vào dữ liệu WD của Data Memory.
      B5: MemWrite = 1 để ghi dữ liệu vào bộ nhớ, ALUControl = 000 để cộng địa chỉ nền với offset và RegWrite = 0, vì không được ghi gì vào RegFile.
  Tóm tắt sự khác biệt giữa lw và sw:
  | Tín hiệu | lw              | sw                     |
  | -------- | --------------- | ---------------------- |
  | ImmSrc   | 0 (imm ở 31:20) | 1 (imm ở 31:25 + 11:7) |
  | MemWrite | 0               | 1                      |
  | RegWrite | 1               | 0                      |
  
  - Với lệnh R-type:
    - Cần thêm một ALUControl để phân biệt hàm, 000 là add, 001 là sub, 010 là and, 011 là or, 101 là set less than
    - Do dính dáng tới lw, sw nên cần thêm 1 bộ ALUSrc, với ALUSrc = 1 thì sẽ là lw, sw khi nhận ImmExtend còn ALUSrc = 0 thì sẽ nhận nội dung rs2 từ RD2
    - Tiếp theo là do kết quả từ ALUResult trở về RegFile nên xung đột với lệnh lw -> Cần 1 bộ ResultSrc với ResultSrc = 0 với R-type để chọn ALUResult còn ResultSrc = 1 với lw để chọn ReadData từ DataMemory
  | Tín hiệu   | lw  | sw  | R-type   |
  | ---------- | --- | --- | -------- |
  | RegWrite   | 1   | 0   | 1        |
  | ImmSrc     | 0   | 1   | -        |
  | ALUSrc     | 1   | 1   | 0        |
  | MemWrite   | 0   | 1   | 0        |
  | ResultSrc  | 1   | -   | 0        |
  | ALUControl | 000 | 000 | tùy chọn |

  - Với lệnh rẽ nhánh
    - Lúc này ImmSrc sẽ mã hóa 2 bit, 00 cho lw, 01 cho sw, 10 cho lệnh rẽ nhánh
    - Thêm 1 bộ cộng để tính PCTarget, dẫn tới cần 1 khối PCSrc với PCSrc = 0 là lệnh cơ bản, PCSrc = 1 là lệnh rẽ nhánh
    - Với bộ ALU thì cần thêm cờ Zero, với kết quả 0 và cờ Zero = 1 thì sẽ là so sánh 2 thanh ghi phục vụ cho lệnh rẽ nhánh

    | Tín hiệu   | lw  | sw  | R-type   | beq       |
    | ---------- | --- | --- | -------- | --------- |
    | RegWrite   | 1   | 0   | 1        | 0         |
    | ImmSrc     | 00  | 01  | –        | 10        |
    | ALUSrc     | 1   | 1   | 0        | 0         |
    | MemWrite   | 0   | 1   | 0        | 0         |
    | ResultSrc  | 1   | –   | 0        | –         |
    | Branch     | 0   | 0   | 0        | 1         |
    | ALUControl | 000 | 000 | tuỳ lệnh | 001 (trừ) |

  - Tóm lại: Control Unit sau 4 loại trên ta sẽ gồm PCSrc, ResultSrc, MemWrite, ALUControl, ALUSrc, ImmSrc, RegWrite
  - 7.3.3 Single-Cycle Control
    - Bảng chân lý cho Main Decoder
  
  | Instruction | Op      | RegWrite | ImmSrc | ALUSrc | MemWrite | ResultSrc | Branch | ALUOp |
  | ----------- | ------- | -------- | ------ | ------ | -------- | --------- | ------ | ----- |
  | lw          | 0000011 | 1        | 00     | 1      | 0        | 1         | 0      | 00    |
  | sw          | 0100011 | 0        | 01     | 1      | 1        | x         | 0      | 00    |
  | R-type      | 0110011 | 1        | xx     | 0      | 0        | 0         | 0      | 10    |
  | beq         | 1100011 | 0        | 10     | 0      | 0        | x         | 1      | 01    |

    - Bảng chân lý cho ALU Decoder
  
  | ALUOps | funct3 | {op[5], funct7[5]} | ALUControl          | Instruction |
  | ------ | ------ | ------------------ | ------------------- | ----------- |
  | 00     | x      | x                  | 000 (add)           | lw, sw      |
  | 01     | x      | x                  | 001 (substract)     | beq         |
  | 10     | 000    | 00, 01, 10         | 000 (add)           | add         |
  |        | 000    | 11                 | 001 (substract)     | sub         |
  |        | 010    | x                  | 101 (set less than) | slt         |
  |        | 110    | x                  | 011 (or)            | or          |
  |        | 111    | x                  | 010 (and)           | and         |

  - 7.3.4 More Instructions
  - 7.3.5 Performance Analysis
    - Lệnh lw là lệnh tốn thời gian nhất
    - Chu kỳ xử lý của bộ đơn chu kỳ là:

      Tc_single = t_pcq_PC + t_mem + max[t_RFread, t_dec + t_ext + t_mux] + t_ALU + t_mem + t_mux + t_RFsetup

    - Hầu hết trong chế tạo, thời gian của ALU, bộ nhớ, Tệp thanh ghi sẽ chậm hơn so với các khối còn lại nên công thức rút gọn còn:
  
      Tc_single = t_pcq_PC + 2t_mem + t_RFread + t_ALU + t_mux + t_RFsetup

    Note: Các lệnh sau có thể chạy ít thời gian hơn nhưng để đảm bảo ta phải cấu hình Clock với thời gian chậm nhất


- 7.4 Multicycle Processor
  - Điểm yếu của bộ xử lý đơn chu kỳ:
    - Cần bộ nhớ lệnh riêng và bộ nhớ dữ liệu riêng
    - Cần chu kỳ Clock cho lệnh chậm nhất
    - Cần bộ cộng (1 ALU và 2 PC)
  - Ý tưởng: chia 1 lệnh thành nhiều bước ngắn, mỗi bước chỉ dùng 1 khối chậm (bộ nhớ / ALU / RegFile) → các bước dài xấp xỉ nhau
    - 1 bộ nhớ chung cho lệnh + dữ liệu: đọc lệnh ở bước 1, đọc/ghi dữ liệu ở bước 4 → không trùng lúc
    - 1 ALU dùng lại: tính PC+4 ở bước 1, tính địa chỉ ở bước 3 → không trùng lúc
    - Lệnh đơn giản ít bước hơn → xong sớm hơn
  - Ví von nhà bếp: single-cycle = nấu cả món trong 1 lượt dài (cần 2 tủ lạnh, 3 con dao); multicycle = chia nhỏ món, dùng chung dụng cụ
  - 7.4.1 Multicycle Datapath
    - Thanh ghi phi kiến trúc (nonarchitectural): giữ kết quả giữa các bước, lập trình viên không thấy
      | Thanh ghi    | Giữ gì                         | Ghi ở bước |
      | ------------ | ------------------------------ | ---------- |
      | IR (IRWrite) | Lệnh vừa đọc                   | 1          |
      | OldPC        | PC của lệnh hiện tại (cho beq) | 1          |
      | A            | Giá trị rs1 (RD1)              | 2          |
      | WriteData    | Giá trị rs2 (RD2, cho sw)      | 2          |
      | ALUOut       | Kết quả ALU                    | 2, 3       |
      | Data         | Dữ liệu đọc từ bộ nhớ (lw)     | 4          |
    - ImmExt KHÔNG cần thanh ghi vì nó chỉ phụ thuộc Instr (IR), không đổi trong suốt lệnh
    - Bộ chọn / tín hiệu mới:
      | Tín hiệu  | Chọn                                                  |
      | --------- | ----------------------------------------------------- |
      | AdrSrc    | Địa chỉ bộ nhớ = PC (lấy lệnh) / ALUOut (lấy dữ liệu) |
      | ALUSrcA   | SrcA = PC / OldPC / A                                 |
      | ALUSrcB   | SrcB = RD2 / ImmExt / hằng 4                          |
      | ResultSrc | Result = ALUOut / Data / ALUResult (3 lựa chọn)       |
      | PCWrite   | Chỉ ghi PC ở bước cần thiết                           |
      | IRWrite   | Chỉ nạp lệnh mới ở bước 1                             |
    - Các bước từng lệnh:
      | Bước | lw                        | sw                               | R-type                   | beq                                                     |
      | ---- | ------------------------- | -------------------------------- | ------------------------ | ------------------------------------------------------- |
      | 1    | Đọc lệnh → IR; PC = PC+4  | như lw                           | như lw                   | như lw (lưu OldPC)                                      |
      | 2    | Đọc rs1 → A               | Đọc rs1 → A, rs2 → WriteData     | Đọc rs1, rs2             | Đọc rs1, rs2; ALU: OldPC+ImmExt → ALUOut (địa chỉ đích) |
      | 3    | ALU: A+ImmExt → ALUOut    | ALU: A+ImmExt → ALUOut           | ALU: rs1 op rs2 → ALUOut | ALU: rs1 − rs2; Zero=1 thì PC = ALUOut                  |
      | 4    | Đọc bộ nhớ[ALUOut] → Data | Ghi WriteData vào bộ nhớ[ALUOut] | Ghi ALUOut vào rd        | –                                                       |
      | 5    | Ghi Data vào rd           | –                                | –                        | –                                                       |
      | Tổng | 5 chu kỳ                  | 4                                | 4                        | 3                                                       |
  - 7.4.2 Multicycle Control
    - Khối điều khiển = Main FSM (thay Main Decoder) + ALU Decoder (giữ nguyên) + Instr Decoder (nhỏ, chỉ tạo ImmSrc từ opcode)
    - Main FSM là máy Moore: đầu ra chỉ phụ thuộc trạng thái hiện tại
    - Quy ước sơ đồ: tín hiệu chọn mux chỉ ghi khi có ý nghĩa; tín hiệu cho phép (RegWrite, MemWrite, IRWrite, PCUpdate, Branch) chỉ ghi khi = 1
    - Các trạng thái và tín hiệu:
      | Trạng thái | Lệnh          | Việc                                                               | Tín hiệu chính                                                              |
      | ---------- | ------------- | ------------------------------------------------------------------ | --------------------------------------------------------------------------- |
      | Fetch      | mọi lệnh      | Đọc lệnh → IR; PC = PC+4                                           | AdrSrc=0, IRWrite, ALUSrcA=00, ALUSrcB=10, ALUOp=00, ResultSrc=10, PCUpdate |
      | Decode     | mọi lệnh      | Đọc rs1 → A, rs2 → WriteData; tính OldPC+ImmExt → ALUOut (cho beq) | ALUSrcA=01, ALUSrcB=01, ALUOp=00                                            |
      | MemAdr     | lw, sw        | A + ImmExt → ALUOut                                                | ALUSrcA=10, ALUSrcB=01, ALUOp=00                                            |
      | MemRead    | lw            | Đọc bộ nhớ[ALUOut] → Data                                          | ResultSrc=00, AdrSrc=1                                                      |
      | MemWB      | lw            | Data → rd                                                          | ResultSrc=01, RegWrite                                                      |
      | MemWrite   | sw            | WriteData → bộ nhớ[ALUOut]                                         | ResultSrc=00, AdrSrc=1, MemWrite                                            |
      | ExecuteR   | R-type        | rs1 op rs2 → ALUOut                                                | ALUSrcA=10, ALUSrcB=00, ALUOp=10                                            |
      | ExecuteI   | addi, andi... | rs1 op ImmExt → ALUOut                                             | ALUSrcA=10, ALUSrcB=01, ALUOp=10                                            |
      | ALUWB      | R, I, jal     | ALUOut → rd                                                        | ResultSrc=00, RegWrite                                                      |
      | BEQ        | beq           | rs1 − rs2; Zero=1 thì PC = ALUOut                                  | ALUSrcA=10, ALUSrcB=00, ALUOp=01, ResultSrc=00, Branch                      |
      | JAL        | jal           | PC = địa chỉ đích; PC+4 → ALUOut                                   | (rồi sang ALUWB)                                                            |
    - Mẹo tiết kiệm 1 chu kỳ: ALU rảnh ở bước Fetch → dùng luôn để tính PC+4
    - Thêm lệnh: addi/andi/ori/slti chỉ cần thêm trạng thái ExecuteI; jal chỉ cần thêm trạng thái JAL → không thêm phần cứng, chỉ sửa FSM
  - 7.4.4 Performance Analysis
    - Số chu kỳ: beq 3; R-type, I-type, jal, sw 4; lw 5
    - CPI trung bình (SPECINT2000: 25% load, 10% store, 11% branch, 2% jump, 52% ALU) = 0,11·3 + 0,64·4 + 0,25·5 = 4,14
    - Chu kỳ clock: Tc_multi = t_pcq + t_dec + 2·t_mux + max[t_ALU, t_mem] + t_setup
    - Ví dụ 7 nm: Tc_multi = 40 + 25 + 60 + 200 + 50 = 375 ps → 100 tỷ lệnh × 4,14 × 375 ps = 155 s
    - So sánh: single-cycle 75 s, multicycle 155 s → multicycle CHẬM HƠN
    - Vì sao: chia lw thành 5 bước nhưng chu kỳ không giảm 5 lần, vì (1) các bước không đều nhau, (2) mỗi bước phải trả "phí thanh ghi" 90 ps (t_pcq + t_setup)
    - Bài học: chỉ tận dụng được lệnh nhanh/chậm khác nhau khi chênh lệch LỚN
    - Ưu điểm: rẻ hơn (1 bộ nhớ, bỏ 2 bộ cộng); nhược: thêm 5 thanh ghi phi kiến trúc + mux
  - Liên quan đề tài:
    - CV32E40P không dùng multicycle (dùng pipeline 4 tầng, mục 7.5)
    - Ý "1 bộ nhớ chung cho lệnh + dữ liệu" = RAM dual-port sẽ dựng (dual-port: đọc lệnh và đọc/ghi dữ liệu CÙNG LÚC được)
    - "Chia nhỏ phải trả phí thanh ghi mỗi bước" = cốt lõi hướng E2 (1, 2, 3, 6 vòng Ascon/lệnh: đánh đổi số chu kỳ và Fmax)

- 7.5 Pipelined Processor
  - Ý tưởng: chia single-cycle thành 5 tầng, 5 lệnh chạy gối nhau như dây chuyền (giặt → sấy → gấp)
    | Tầng          | Việc                            |
    | ------------- | ------------------------------- |
    | F (Fetch)     | Đọc lệnh từ bộ nhớ lệnh         |
    | D (Decode)    | Đọc register file, giải mã lệnh |
    | E (Execute)   | ALU tính toán                   |
    | M (Memory)    | Đọc/ghi bộ nhớ dữ liệu          |
    | W (Writeback) | Ghi kết quả vào register file   |
  - Mỗi tầng chỉ 1 khối chậm → chu kỳ ngắn (200 ps theo tầng chậm nhất là bộ nhớ)
  - Độ trễ 1 lệnh: 5 × 200 = 1000 ps (LÂU HƠN single-cycle 680 ps) nhưng thông lượng 1 lệnh/200 ps (nhanh hơn ~3,4 lần) → thông lượng quan trọng hơn độ trễ
  - Register file: GHI nửa đầu chu kỳ (sườn xuống), ĐỌC nửa sau → lệnh ở W và lệnh ở D cùng chu kỳ vẫn trao đổi được
  - 7.5.1 Pipelined Datapath
    - Chèn 4 thanh ghi pipeline giữa 5 tầng; tín hiệu có hậu tố F/D/E/M/W theo tầng
    - Quy tắc vàng: MỌI tín hiệu của 1 lệnh phải đi qua pipeline CÙNG NHAU
    - Lỗi mẫu: dùng RdD (tầng D) để ghi ResultW (tầng W) → ghi nhầm thanh ghi (s5 thay vì s2)
    - Sửa: chuyền Rd theo lệnh: RdD → RdE → RdM → RdW; RdW + ResultW về register file cùng lúc (ví von: món ăn luôn kèm phiếu số bàn)
  - 7.5.2 Pipelined Control: dùng lại khối điều khiển single-cycle (giải mã ở tầng D); tín hiệu điều khiển (RegWrite, MemWrite, ResultSrc...) cũng phải chuyền theo lệnh tới đúng tầng dùng nó
  - 7.5.3 Hazards
    - Hazard: lệnh sau cần kết quả lệnh trước khi lệnh trước chưa xong
      - Data hazard (RAW – đọc sau ghi): đọc thanh ghi chưa được ghi xong. Xảy ra khi 1 trong 2 lệnh NGAY SAU đọc thanh ghi vừa bị ghi
      - Control hazard: chưa biết nạp lệnh nào tiếp theo (beq biết kết quả muộn ở tầng E)
    - Cách phần mềm: chèn nop (software interlock) → khó lập trình, chậm, không lý tưởng
    - Forwarding (bypassing): chuyền kết quả từ tầng M hoặc W thẳng về tầng E của lệnh sau, qua mux trước ALU (không mất chu kỳ)
      - Hazard Unit so Rs1E/Rs2E với RdM/RdW, có xét RegWriteM/RegWriteW (sw, beq không ghi → không forward)
      - Không forward x0: lệnh ghi vào x0 vẫn có kết quả ALU ≠ 0, forward sẽ SAI
      - Ưu tiên tầng M hơn W: lệnh ở M là lệnh MỚI hơn (ghi gần nhất)
      ```
      if ((Rs1E == RdM) & RegWriteM) & (Rs1E != 0)      ForwardAE = 10   // từ Memory
      else if ((Rs1E == RdW) & RegWriteW) & (Rs1E != 0) ForwardAE = 01   // từ Writeback
      else                                              ForwardAE = 00   // từ register file
      ```
    - Stall (dừng chờ): khi forwarding không kịp – lw có dữ liệu ở CUỐI tầng M, lệnh sau cần ở ĐẦU tầng E → không thể chuyền thứ chưa có
      - Ví dụ: lw s7, 40(s0) ; and s8, s7, t3 → and đứng chờ ở D thêm 1 chu kỳ, rồi nhận s7 forward từ W
      - Phần cứng: (1) phát hiện: lw ở tầng E và RdE trùng Rs1D/Rs2D; (2) đóng băng F, D (StallF, StallD); (3) xoá tầng E (FlushE) → bong bóng (bubble) = nop
      - Bắt buộc flush E: nếu không, thanh ghi E chụp bản sao lệnh đang chờ (với giá trị cũ) → lệnh chạy 2 lần, lần đầu sai
      - Quy tắc: dừng 1 tầng → dừng mọi tầng phía trước, flush thanh ghi ngay sau nó
      ```
      lwStall = ResultSrcE0 & ((Rs1D == RdE) | (Rs2D == RdE))
      StallF = StallD = lwStall
      ```
    - Control hazard: dự đoán "không nhảy", cứ nạp lệnh tiếp theo
      - Đoán đúng: không mất gì; đoán sai (nhánh được thực hiện): xoá 2 lệnh đã nạp nhầm (FlushD, FlushE), mất 2 chu kỳ = branch misprediction penalty
      - Ví von: gặp ngã ba cứ đi thẳng, sai thì quay đầu (tốt hơn đứng chờ ở mọi ngã ba)
      ```
      FlushD = PCSrcE
      FlushE = lwStall | PCSrcE
      ```
    - Tóm tắt: data hazard → forwarding nếu kịp, không thì stall; control hazard → stall hoặc dự đoán + flush khi sai
  - 7.5.4 Performance Analysis
    - CPI (SPECINT2000, 40% load phải stall, 50% branch đoán sai): load 1,4; branch 2; jump 3; còn lại 1 → CPI = 1,25
    - Tc_pipelined = max[Fetch: t_pcq + t_mem + t_setup; Decode: 2(t_RFread + t_setup); Execute: t_pcq + 4t_mux + t_ALU + t_AND-OR + t_setup; Memory: t_pcq + t_mem + t_setup; Writeback: 2(t_pcq + t_mux + t_RFsetup)] = 350 ps (tầng E lâu nhất)
    - So sánh 3 kiểu (100 tỷ lệnh):
      | Kiểu         | CPI  | Chu kỳ | Thời gian |
      | ------------ | ---- | ------ | --------- |
      | Single-cycle | 1    | 750 ps | 75 s      |
      | Multicycle   | 4,14 | 375 ps | 155 s     |
      | Pipeline     | 1,25 | 350 ps | 44 s      |
    - Không đạt 5 lần vì: hazard (CPI > 1), phí thanh ghi (clk-to-Q + setup) phải trả ở MỖI tầng, các tầng không cân bằng
  - Liên quan đề tài:
    - CV32E40P: pipeline 4 tầng (IF, ID, EX, WB)
    - Lệnh Ascon (bài 1) đọc 10 thanh ghi state ở tầng ID nhưng KHÔNG có forwarding → ràng buộc: lệnh ngay trước không được ghi thanh ghi state; lw vào state phải cách ≥ 2 lệnh (= "chèn nop bằng phần mềm" mà sách chê)
    - Hướng E1 = thêm Hazard Unit (stall/forward) cho lệnh Ascon để bỏ ràng buộc trên
    - Chương 4 phải tính đúng: thời gian = số lệnh × CPI × chu kỳ (lệnh Ascon giảm số lệnh nhưng có thể làm đường găng dài thêm)

- 7.6 HDL Representation (SystemVerilog – chỉ đọc cột SV, bỏ VHDL)
  - Code CPU single-cycle (7.3) viết thành SV; bộ nhớ lệnh/dữ liệu tách khỏi datapath, nối bằng bus địa chỉ/dữ liệu. Bộ xử lý hoàn chỉnh phải đọc được DỮ LIỆU từ vùng chứa lệnh (vd hằng số .rodata) → lý do dùng 1 RAM chung
  - Cây phân cấp và đối chiếu CV32E40P:
    | DDCA                 | CV32E40P (hw/rtl/cv32e40p/)                      |
    | -------------------- | ------------------------------------------------ |
    | top                  | hw/rtl/soc/cv32e40p_system_top.sv (SoC của mình) |
    | riscvsingle          | cv32e40p_core.sv                                 |
    | controller / maindec | cv32e40p_decoder.sv, cv32e40p_controller.sv      |
    | regfile              | cv32e40p_register_file_ff.sv                     |
    | alu                  | cv32e40p_alu.sv                                  |
    | (tầng pipeline)      | cv32e40p_if_stage / id_stage / ex_stage .sv      |
    | imem, dmem           | RAM trong SoC của mình                           |
  - riscvsingle: module CPU, chỉ nối controller + datapath. Cổng: PC ra / Instr vào; ALUResult, WriteData, MemWrite ra / ReadData vào
    - controller nhận Instr[6:0] (op), Instr[14:12] (funct3), Instr[30] (funct7b5), Zero
    - Nối cổng theo thứ tự (positional); CV32E40P nối theo tên .clk_i(clk) → tự viết nên dùng theo tên
    - PCSrc dùng mà không khai báo → dây ngầm 1 bit (dễ lỗi; code chuyên nghiệp dùng `default_nettype none)
  - controller = maindec + aludec; ALUOp, Branch là dây nội bộ
    - `assign PCSrc = Branch & Zero | Jump;` → nhảy nếu (rẽ nhánh VÀ bằng nhau) HOẶC jal (cổng AND + OR Hình 7.16)
  - maindec = bảng giải mã viết thành case:
    - `{RegWrite, ImmSrc, ALUSrc, MemWrite, ResultSrc, Branch, ALUOp, Jump} = controls` → gói 11 tín hiệu thành 1 bó 11 bit
    - `always_comb case(op) 7'b0000011: controls = 11'b1_00_1_0_01_0_00_0; // lw` – mỗi case = 1 hàng bảng; `_` chỉ để dễ đọc; x = don't care
  - aludec: case lồng (ALUOp → funct3); RtypeSub = funct7b5 & op[5]: phải kiểm tra op[5] vì addi số âm có bit 30 = 1 (thuộc immediate) → không được hiểu nhầm thành sub
  - datapath: mỗi dòng = 1 khối trên Hình 7.15; 3 nhóm: logic PC (flopr, 2 adder, pcmux), regfile + extend (A1 = Instr[19:15] rs1, A2 = Instr[24:20] rs2, A3 = Instr[11:7] rd), ALU (srcbmux, alu, resultmux). Mỗi mux ↔ 1 tín hiệu điều khiển (PCSrc, ALUSrc, ResultSrc)
  - Khối chung (7.6.2):
    | Khối    | Cú pháp học được                                                                                                             |
    | ------- | ---------------------------------------------------------------------------------------------------------------------------- |
    | adder   | `assign y = a + b;`                                                                                                          |
    | extend  | `{20{instr[31]}}` lặp bit dấu 20 lần; `{A, B}` ghép bit → mở rộng dấu bằng phần cứng; B/J-type thêm `1'b0` cuối              |
    | flopenr | `#(parameter WIDTH = 8)`; `always_ff @(posedge clk, posedge reset)`; `<=` non-blocking; `en` = 0 giữ nguyên (cách làm stall) |
    | mux3    | `assign y = s[1] ? d2 : (s[0] ? d1 : d0);` (toán tử ? : như C)                                                               |
    - `#(32)` khi gắn khối = truyền tham số độ rộng 32 bit; `32'd4` = số 4 rộng 32 bit hệ thập phân; `7'b…` hệ nhị phân
  - 7.6.3 Testbench (ad hoc testing):
    - `initial` chạy 1 lần (reset 22 rồi thả); `always` tạo clock chu kỳ 10; `#n` chờ n đơn vị thời gian (chỉ mô phỏng)
    - Kiểm tra ở negedge clk: ghi 25 vào địa chỉ 100 → "Simulation succeeded" (giống tb của mình kiểm tra result_o = 42)
    - imem/dmem: `logic [31:0] RAM[63:0]` (64 word); `$readmemh("riscvtest.txt", RAM)` nạp file hex; `RAM[a[31:2]]` = địa chỉ byte / 4 → số thứ tự word
    - ⚠️ Không chép dmem cho FPGA:
      | Sách                       | RAM của mình (cần BRAM)                    |
      | -------------------------- | ------------------------------------------ |
      | Đọc tổ hợp (assign rd = …) | Đọc có clock trong always_ff → mới ra BRAM |
      | 64 word                    | ~32 KB (8192 word)                         |
      | Ghi nguyên word            | Byte-enable 4 bit (cho sb/sh của C)        |
      | 2 bộ nhớ riêng             | 1 RAM dual-port chung lệnh + dữ liệu       |
  - 🔑 Liên quan đề tài – thêm lệnh vào decoder:
    | Lệnh mới                       | Phải làm                                            |
    | ------------------------------ | --------------------------------------------------- |
    | Dùng phần cứng có sẵn (addi)   | Chỉ thêm 1 case                                     |
    | Cần phần cứng mới (jal, Ascon) | Thêm bit tín hiệu + case + khối phần cứng + nối dây |
    - Lệnh Ascon: (1) decoder thêm AsconEn + case opcode 0x0B/funct3 = 3; (2) module 1 round; (3) mux 10 thanh ghi trong regfile; (4) nối AsconEn qua id_stage
    - Tín hiệu mới phải = 0 với mọi lệnh khác (đặt mặc định); decoder CV32E40P gán từng tín hiệu riêng trong case, mặc định ở đầu khối
    - `{x13, x12}` – ghép 2 thanh ghi 32 bit thành 1 word 64 bit cho khối Ascon

- 7.7 Advanced Microarchitecture (tóm tắt – đọc lướt)
  | Kỹ thuật           | Ý tưởng                                                              | Ví von                          |
  | ------------------ | -------------------------------------------------------------------- | ------------------------------- |
  | Deep pipeline      | 10–20 tầng → chu kỳ ngắn hơn, nhưng hazard đắt hơn, phí thanh ghi tăng | Nhiều công nhân, mỗi người ít việc |
  | Micro-operations   | Lệnh phức tạp tách thành nhiều lệnh nhỏ bên trong CPU                 | Công thức dài chia bước nhỏ     |
  | Branch prediction  | Đoán nhánh theo lịch sử → đoán đúng thì không flush                  | GPS nhớ bạn hay rẽ trái         |
  | Superscalar        | Mỗi chu kỳ chạy 2+ lệnh (nhiều ALU)                                  | Mở nhiều làn đường              |
  | Out-of-order       | Lệnh đủ dữ liệu chạy trước, không theo thứ tự → né stall             | Món nào sẵn nguyên liệu nấu trước |
  | Register renaming  | Thanh ghi ẩn để tránh xung đột giả khi chạy không theo thứ tự        | Đặt thêm bàn phụ                |
  | Multithreading     | 1 lõi xen kẽ nhiều luồng; luồng này chờ thì luồng kia chạy           | Nấu song song 2 nồi             |
  | Multiprocessors    | Nhiều lõi trên 1 chip                                                | Thuê thêm đầu bếp               |
  - 7.8–7.9: góc nhìn thực tế (CPU thương mại) + tóm tắt chương
  - Liên quan đề tài: CV32E40P không dùng các kỹ thuật trên (4 tầng, 1 lệnh/chu kỳ, đúng thứ tự, đoán nhánh đơn giản) – CPU nhúng nhỏ, ít mạch, tiết kiệm điện → muốn tăng tốc thì thêm lệnh chuyên dụng (ISE) là hợp lý → dùng biện luận ở Chương 2
