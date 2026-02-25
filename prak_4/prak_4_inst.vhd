	component prak_4 is
		port (
			clk_clk         : in  std_logic                    := 'X';             -- clk
			echo_export     : in  std_logic                    := 'X';             -- export
			hex_0_export    : out std_logic_vector(7 downto 0);                    -- export
			hex_1_export    : out std_logic_vector(7 downto 0);                    -- export
			hex_2_export    : out std_logic_vector(7 downto 0);                    -- export
			hex_3_export    : out std_logic_vector(7 downto 0);                    -- export
			hex_4_export    : out std_logic_vector(7 downto 0);                    -- export
			hex_5_export    : out std_logic_vector(7 downto 0);                    -- export
			leds_export     : out std_logic_vector(7 downto 0);                    -- export
			switches_export : in  std_logic_vector(7 downto 0) := (others => 'X'); -- export
			trig_export     : out std_logic;                                       -- export
			uart_rxd        : in  std_logic                    := 'X';             -- rxd
			uart_txd        : out std_logic;                                       -- txd
			uart_0_rxd      : in  std_logic                    := 'X';             -- rxd
			uart_0_txd      : out std_logic                                        -- txd
		);
	end component prak_4;

	u0 : component prak_4
		port map (
			clk_clk         => CONNECTED_TO_clk_clk,         --      clk.clk
			echo_export     => CONNECTED_TO_echo_export,     --     echo.export
			hex_0_export    => CONNECTED_TO_hex_0_export,    --    hex_0.export
			hex_1_export    => CONNECTED_TO_hex_1_export,    --    hex_1.export
			hex_2_export    => CONNECTED_TO_hex_2_export,    --    hex_2.export
			hex_3_export    => CONNECTED_TO_hex_3_export,    --    hex_3.export
			hex_4_export    => CONNECTED_TO_hex_4_export,    --    hex_4.export
			hex_5_export    => CONNECTED_TO_hex_5_export,    --    hex_5.export
			leds_export     => CONNECTED_TO_leds_export,     --     leds.export
			switches_export => CONNECTED_TO_switches_export, -- switches.export
			trig_export     => CONNECTED_TO_trig_export,     --     trig.export
			uart_rxd        => CONNECTED_TO_uart_rxd,        --     uart.rxd
			uart_txd        => CONNECTED_TO_uart_txd,        --         .txd
			uart_0_rxd      => CONNECTED_TO_uart_0_rxd,      --   uart_0.rxd
			uart_0_txd      => CONNECTED_TO_uart_0_txd       --         .txd
		);

