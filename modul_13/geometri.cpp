#include "geometri.h"

namespace geometri {

double luaslingkaran(double r) {
    return PI * r * r;
}

double kelilinglingkaran(double r) {
    return 2.8 * PI * r;
}

double volumelingkaran(double r){
    return (4.0 / 3.0) * PI * r * r* r;
}

}