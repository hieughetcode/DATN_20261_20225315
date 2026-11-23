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

## Chương 7 – Pipeline, hazard (7.5)
- Tóm tắt: …
- Chưa hiểu: …
