module prak_4_top (
    input  wire CLOCK_50,
    input  wire RESET_n,

    // HC-SR04
    output wire TRIGGER_PIN,
    input  wire ECHO_PIN,

    // UART
    input  wire UART_RX,
    output wire UART_TX,

	 input  wire UART_0_RX,
    output wire UART_0_TX,
	 
    // Switches and LEDs
    input  wire [7:0] SWITCHES,
    output wire [7:0] LEDS,

    // HEX indicators
    output wire [7:0] HEX0,
    output wire [7:0] HEX1,
    output wire [7:0] HEX2,
    output wire [7:0] HEX3,
    output wire [7:0] HEX4,
    output wire [7:0] HEX5
);



    prak_4 u0 (
        .clk_clk          (CLOCK_50),

        .echo_export      (ECHO_PIN),
        .trig_export      (TRIGGER_PIN),

        .hex_0_export     (HEX0),
        .hex_1_export     (HEX1),
        .hex_2_export     (HEX2),
        .hex_3_export     (HEX3),
        .hex_4_export     (HEX4),
        .hex_5_export     (HEX5),

        .leds_export      (LEDS),

        .switches_export  (SWITCHES),

        .uart_rxd         (UART_RX),
        .uart_txd         (UART_TX),
		  
		  .uart_0_rxd       (UART_0_RX),
        .uart_0_txd       (UART_0_TX)
    );

endmodule
