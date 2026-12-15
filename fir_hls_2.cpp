
#include <ap_int.h>

void fir_hls2(
    ap_int<8>   coef_in,
    ap_uint<3>  coef_addr,
    bool        coef_we,
    ap_int<8>   data_in,
    ap_int<19> *data_out
) {
    #pragma HLS INTERFACE ap_ctrl_none port=return
    #pragma HLS INTERFACE ap_hs   port=data_in
    #pragma HLS INTERFACE ap_vld  port=data_out

    static ap_int<8>  x[8]    = {0, 0, 0, 0, 0, 0, 0, 0};
    static ap_int<8>  coef[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    static ap_uint<8> loaded  = 0;

    #pragma HLS ARRAY_PARTITION variable=x complete
    #pragma HLS ARRAY_PARTITION variable=coef complete

    while (1) {
        #pragma HLS PIPELINE II=1

        // ======== recebimento de coeficientes
        if (loaded != 0xFF) {

            if (coef_we) {
                coef[coef_addr]   = coef_in;
                loaded[coef_addr] = 1;
            }
        }

        // ======== processamento
        else {

            // Leitura ap_hs.
            ap_int<8> sample = data_in;

            // Deslocamento das amostras.
            for (int i = 7; i > 0; i--) {
                #pragma HLS UNROLL
                x[i] = x[i-1];
            }

            x[0] = sample;

            // y[n] = soma de coef[k] * x[k].
            ap_int<19> acc = 0;

            for (int k = 0; k < 8; k++) {
                #pragma HLS UNROLL
                acc += coef[k] * x[k];
            }

            // Escrita ap_vld.
            *data_out = acc;
        }
    }
}
