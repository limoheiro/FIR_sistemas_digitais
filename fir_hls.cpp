#include <ap_int.h>

/*
 * ========Sinais obrigatórios
 | *Sinal | Direção | Largura | Descrição |        *
 | :--- | :--- | :---: | :--- |
 | `clk` | Entrada | 1 | Clock |
 | `reset` | Entrada | 1 | Reset |
 | `coef_in` | Entrada | 8 | Valor do coeficiente com sinal |
 | `coef_addr` | Entrada | 3 | Endereço do coeficiente (0 a 7) |
 | `coef_we` | Entrada | 1 | Habilita escrita do coeficiente |
 | `data_in` | Entrada | 8 | Amostra de entrada com sinal |
 | `data_valid` | Entrada | 1 | Indica amostra válida |
 | `data_ready` | Saída | 1 | Indica capacidade de aceitar amostra |
 | `data_out` | Saída | 19 | Resultado com sinal |
 | `out_valid` | Saída | 1 | Indica resultado válido |
 */
void fir_hls1(
    ap_int<8>   coef_in,
    ap_uint<3>  coef_addr,
    bool        coef_we,
    ap_int<8>   data_in,
    ap_int<19> *data_out
) {
    #pragma HLS INTERFACE ap_ctrl_none port=return
    #pragma HLS INTERFACE ap_hs   port=data_in
    #pragma HLS INTERFACE ap_vld  port=data_out

    // Historico das amostras: x[0] e a mais nova
    static ap_int<8>  x[8]    = {0, 0, 0, 0, 0, 0, 0, 0};
    static ap_int<8>  coef[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    static ap_uint<8> loaded  = 0;

    while (1) {
        // ======== recebimento de coeficientes
        if (loaded != 0xFF) {
            if (coef_we) {
                coef[coef_addr]   = coef_in;
                loaded[coef_addr] = 1;
            }
        }
        // ======== processamento
        else {

            ap_int<8> sample = data_in;

            for (int i = 7; i > 0; i--) x[i] = x[i-1];
            x[0] = sample;

            ap_int<19> acc = 0;
            for (int k = 0; k < 8; k++) {
                acc += coef[k] * x[k];
            }


            *data_out = acc;
        }
    }
}
