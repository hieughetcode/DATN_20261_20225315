
## 125 MHz clock
set_property -dict {PACKAGE_PIN H16 IOSTANDARD LVCMOS33} [get_ports {clk_125mhz_i}]
# KHÔNG khai create_clock ở đây: IP clk_wiz_0 đã tự khai clock 125 MHz cho cổng này; khai thêm -> ghi đè
# (critical warning Constraints 18-1055/1056). Từ 12/12 không còn FF nào chạy thẳng bằng clk_125mhz_i
# (mạch reset chuyển sang clk 25 MHz) nên hết TIMING-17/27 của 09/12.
# create_clock -name clk_125mhz -period 8.000 [get_ports {clk_125mhz_i}]

## Reset button BTN0
set_property -dict {PACKAGE_PIN D19 IOSTANDARD LVCMOS33} [get_ports {btn0_i}]

## Four user LEDs
set_property -dict {PACKAGE_PIN R14 IOSTANDARD LVCMOS33} [get_ports {led_o[0]}]
set_property -dict {PACKAGE_PIN P14 IOSTANDARD LVCMOS33} [get_ports {led_o[1]}]
set_property -dict {PACKAGE_PIN N16 IOSTANDARD LVCMOS33} [get_ports {led_o[2]}]
set_property -dict {PACKAGE_PIN M14 IOSTANDARD LVCMOS33} [get_ports {led_o[3]}]
