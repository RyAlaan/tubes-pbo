#include "simulasi_web.h"

#include <cmath>
#include <iomanip>
#include <ostream>
#include <sstream>

namespace {

void tulisGrid(std::ostream &o, const std::vector<std::vector<int>> &grid) {
    o << '[';
    for (std::size_t y = 0; y < grid.size(); ++y) {
        if (y) o << ',';
        o << '[';
        for (std::size_t x = 0; x < grid[y].size(); ++x) {
            if (x) o << ',';
            o << grid[y][x];
        }
        o << ']';
    }
    o << ']';
}

void tulisKoordinat(std::ostream &o,
                    const std::vector<Coordinate> &daftar) {
    o << '[';
    for (std::size_t i = 0; i < daftar.size(); ++i) {
        if (i) o << ',';
        o << '[' << daftar[i].x << ',' << daftar[i].y << ']';
    }
    o << ']';
}

}  // namespace

SimulasiWeb::SimulasiWeb(int lebar, int tinggi, float baterai)
    : peta_(tinggi, lebar),
      perencana_(),
      baterai_(baterai),
      lidar_(),
      ultra_(),
      posisi_{0, 0},
      arahX_(1),
      arahY_(0),
      peringatanLow_(false) {}

bool SimulasiWeb::setTujuan(int x, int y) { return peta_.setGoal(x, y); }

bool SimulasiWeb::tambahRintangan(int x, int y) {
    return peta_.setBlock(x, y);
}

bool SimulasiWeb::tambahRintanganTersembunyi(int x, int y) {
    return peta_.setHiddenBlock(x, y);
}

void SimulasiWeb::putarKe(const Coordinate &next) {
    int dx = next.x - posisi_.x;
    int dy = next.y - posisi_.y;
    if (dx != arahX_ || dy != arahY_) {
        arahX_ = dx;
        arahY_ = dy;
        baterai_.decreasePower(BIAYA_PUTAR);
    }
}

bool SimulasiWeb::pindaiLingkungan() {
    bool baru = false;

    auto pindai = [&](Sensor &s) {
        s.update(peta_, posisi_.x, posisi_.y, arahX_, arahY_);
        for (const HasilDeteksi &d : s.getDeteksi()) {
            if (!peta_.isInGrid(d.x, d.y)) continue;  // tembok batas arena
            if (peta_.isClearArea(d.x, d.y)) {
                peta_.setBlock(d.x, d.y);
                baru = true;
            }
        }
    };

    pindai(lidar_);
    pindai(ultra_);
    return baru;
}

std::string SimulasiWeb::snapshot() const {
    const Coordinate tujuan = peta_.getTujuan();
    const float baterai = baterai_.getPercentage();

    std::ostringstream o;
    o << "{\"x\":" << posisi_.x << ",\"y\":" << posisi_.y
      << ",\"arahX\":" << arahX_ << ",\"arahY\":" << arahY_
      << ",\"baterai\":" << std::fixed << std::setprecision(1) << baterai
      << ",\"tujuan\":[" << tujuan.x << ',' << tujuan.y << ']'
      << ",\"low\":" << (baterai_.isLowBattery() ? "true" : "false")
      << ",\"cutoff\":" << (baterai_.isCutOff() ? "true" : "false")
      << ",\"dikenal\":";
    tulisGrid(o, peta_.getKnownGrid());
    o << ",\"nyata\":";
    tulisGrid(o, peta_.getRealGrid());
    o << ",\"jejak\":";
    tulisKoordinat(o, jejak_);
    o << ",\"jalur\":";
    tulisKoordinat(o, jalur_);
    o << '}';
    return o.str();
}

void SimulasiWeb::catatFrame() { frame_.push_back(snapshot()); }

std::string SimulasiWeb::jalankan() {
    frame_.clear();
    jejak_.clear();
    jejak_.push_back(posisi_);
    peringatanLow_ = false;

    const Coordinate tujuan = peta_.getTujuan();
    bool berhasil = false;

    jalur_ = perencana_.rencanakan(peta_, posisi_, tujuan);
    catatFrame();

    if (posisi_ == tujuan) {
        berhasil = true;
    } else if (!jalur_.empty()) {
        while (posisi_ != tujuan) {
            if (baterai_.isCutOff()) break;

            Coordinate next = jalur_.front();
            putarKe(next);

            if (pindaiLingkungan()) {  // ada rintangan baru -> replan
                jalur_ = perencana_.rencanakan(peta_, posisi_, tujuan);
                catatFrame();
                if (jalur_.empty()) break;
                continue;
            }

            if (baterai_.isCutOff()) break;

            if (!peta_.isInGrid(next.x, next.y)) {
                jalur_.clear();
                catatFrame();
                break;
            }

            if (peta_.isFilled(next.x, next.y)) {
                if (peta_.isClearArea(next.x, next.y))
                    peta_.setBlock(next.x, next.y);
                jalur_ = perencana_.rencanakan(peta_, posisi_, tujuan);
                catatFrame();
                if (jalur_.empty()) break;
                continue;
            }

            baterai_.decreasePower(BIAYA_LANGKAH);
            posisi_ = next;
            jejak_.push_back(posisi_);
            jalur_.erase(jalur_.begin());
            if (baterai_.isLowBattery() && !peringatanLow_)
                peringatanLow_ = true;
            catatFrame();
        }
        berhasil = (posisi_ == tujuan);
    }

    std::ostringstream o;
    o << "{\"ok\":" << (berhasil ? "true" : "false") << ",\"frames\":[";
    for (std::size_t i = 0; i < frame_.size(); ++i) {
        if (i) o << ',';
        o << frame_[i];
    }
    o << "]}";
    return o.str();
}
