
module prak_4 (
	clk_clk,
	echo_export,
	hex_0_export,
	hex_1_export,
	hex_2_export,
	hex_3_export,
	hex_4_export,
	hex_5_export,
	leds_export,
	switches_export,
	trig_export,
	uart_rxd,
	uart_txd,
	uart_0_rxd,
	uart_0_txd);	

	input		clk_clk;
	input		echo_export;
	output	[7:0]	hex_0_export;
	output	[7:0]	hex_1_export;
	output	[7:0]	hex_2_export;
	output	[7:0]	hex_3_export;
	output	[7:0]	hex_4_export;
	output	[7:0]	hex_5_export;
	output	[7:0]	leds_export;
	input	[7:0]	switches_export;
	output		trig_export;
	input		uart_rxd;
	output		uart_txd;
	input		uart_0_rxd;
	output		uart_0_txd;
endmodule
