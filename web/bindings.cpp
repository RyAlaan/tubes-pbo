#include <emscripten/bind.h>

#include "simulasi_web.h"

// Binding embind: kelas C++ "Simulasi" dipanggil dari JavaScript sebagai
//   const sim = new Module.Simulasi(lebar, tinggi, baterai);
EMSCRIPTEN_BINDINGS(amr_web) {
    emscripten::class_<SimulasiWeb>("Simulasi")
        .constructor<int, int, float>()
        .function("setTujuan", &SimulasiWeb::setTujuan)
        .function("tambahRintangan", &SimulasiWeb::tambahRintangan)
        .function("tambahRintanganTersembunyi",
                  &SimulasiWeb::tambahRintanganTersembunyi)
        .function("jalankan", &SimulasiWeb::jalankan);
}
