#ifndef PLANETINFO_H
#define PLANETINFO_H

#include <string>
#include <map>

struct PlanetData {
    std::string name;
    std::string diameter;
    std::string mass;
    std::string distanceFromSun;
    std::string rotationPeriod;
    std::string revolutionPeriod;
    std::string surfaceTemp;
    std::string characteristics;
    std::string funFact;
};

// Data untuk semua planet
inline std::map<int, PlanetData> getPlanetDatabase() {
    std::map<int, PlanetData> planets;
    
    // 0 = MATAHARI / SUN
    planets[0] = {
        "Matahari (Sun)",
        "1,392,700 km",
        "1.989 x 10^30 kg (333,000x Bumi)",
        "0 km (pusat tata surya)",
        "~25 hari (di khatulistiwa)",
        "-",
        "5,500 C (permukaan), 15 juta C (inti)",
        "Bintang kelas G, terdiri 73% Hidrogen & 25% Helium. Menghasilkan energi melalui fusi nuklir.",
        "Matahari mengandung 99.86% massa seluruh tata surya! Setiap detik, 4 juta ton massa diubah menjadi energi."
    };
    
    // 1 = MERKURIUS / MERCURY
    planets[1] = {
        "Merkurius (Mercury)",
        "4,879 km",
        "3.285 x 10^23 kg (0.055x Bumi)",
        "57.9 juta km dari Matahari",
        "59 hari Bumi",
        "88 hari Bumi",
        "-173 C (malam) hingga 427 C (siang)",
        "Planet terkecil & tercepat mengorbit. Tidak punya atmosfer. Permukaannya penuh kawah seperti Bulan.",
        "1 hari di Merkurius = 176 hari Bumi! Jadi 1 hari lebih lama dari 1 tahunnya (88 hari)."
    };
    
    // 2 = VENUS
    planets[2] = {
        "Venus",
        "12,104 km",
        "4.867 x 10^24 kg (0.815x Bumi)",
        "108.2 juta km dari Matahari",
        "243 hari Bumi (mundur!)",
        "225 hari Bumi",
        "462 C (terpanas di tata surya)",
        "Atmosfer tebal CO2 menciptakan efek rumah kaca ekstrem. Berputar mundur (retrograde). Terlihat paling terang dari Bumi.",
        "Venus berputar mundur! Matahari terbit di barat. Tekanan atmosfernya 92x Bumi - seperti 900m di bawah laut!"
    };
    
    // 3 = BUMI / EARTH
    planets[3] = {
        "Bumi (Earth)",
        "12,742 km",
        "5.972 x 10^24 kg",
        "149.6 juta km dari Matahari (1 AU)",
        "24 jam (1 hari)",
        "365.25 hari (1 tahun)",
        "15 C (rata-rata)",
        "Satu-satunya planet berpenghuni. 71% air. Atmosfer 78% Nitrogen, 21% Oksigen. Punya medan magnet pelindung.",
        "Bumi bergerak 107,000 km/jam mengelilingi Matahari! Kamu sedang melaju super cepat tanpa sadar."
    };
    
    // 4 = BULAN / MOON
    planets[4] = {
        "Bulan (Moon)",
        "3,474 km",
        "7.342 x 10^22 kg (0.012x Bumi)",
        "384,400 km dari Bumi",
        "27.3 hari (tidal locked)",
        "27.3 hari (mengelilingi Bumi)",
        "-173 C (malam) hingga 127 C (siang)",
        "Satelit alami Bumi. Selalu menunjukkan sisi yang sama ke Bumi (tidal locking). Menyebabkan pasang surut air laut.",
        "Bulan menjauh 3.8 cm per tahun dari Bumi! Jutaan tahun lalu, Bulan tampak jauh lebih besar di langit."
    };
    
    // 5 = MARS
    planets[5] = {
        "Mars",
        "6,779 km",
        "6.39 x 10^23 kg (0.107x Bumi)",
        "227.9 juta km dari Matahari",
        "24.6 jam (mirip Bumi!)",
        "687 hari Bumi (1.9 tahun)",
        "-63 C (rata-rata)",
        "Planet Merah karena oksida besi (karat). Punya gunung tertinggi: Olympus Mons (21 km). Atmosfer tipis 95% CO2.",
        "Mars punya badai debu terbesar di tata surya - bisa menutupi seluruh planet selama berbulan-bulan!"
    };
    
    // 6 = JUPITER
    planets[6] = {
        "Jupiter",
        "139,820 km",
        "1.898 x 10^27 kg (318x Bumi)",
        "778.5 juta km dari Matahari",
        "10 jam (tercepat!)",
        "11.9 tahun Bumi",
        "-108 C (awan teratas)",
        "Planet terbesar. Raksasa gas (90% Hidrogen). Great Red Spot: badai raksasa 2x ukuran Bumi, aktif 300+ tahun. Punya 95 bulan!",
        "Jupiter melindungi Bumi! Gravitasinya 'menyedot' asteroid & komet yang bisa menabrak Bumi."
    };
    
    // 7 = SATURNUS / SATURN
    planets[7] = {
        "Saturnus (Saturn)",
        "116,460 km",
        "5.683 x 10^26 kg (95x Bumi)",
        "1.43 miliar km dari Matahari",
        "10.7 jam",
        "29.4 tahun Bumi",
        "-139 C (rata-rata)",
        "Terkenal dengan cincinnya yang spektakuler (terbuat dari es & batu). Raksasa gas kedua terbesar. Densitas lebih rendah dari air!",
        "Saturnus bisa mengapung di air (kalau ada kolam sebesar itu)! Cincinnya hanya setebal 10-100 meter tapi lebarnya 282,000 km!"
    };
    
    // 8 = URANUS
    planets[8] = {
        "Uranus",
        "50,724 km",
        "8.681 x 10^25 kg (14.5x Bumi)",
        "2.87 miliar km dari Matahari",
        "17.2 jam (mundur!)",
        "84 tahun Bumi",
        "-197 C (terdingin)",
        "Raksasa es berwarna biru kehijauan (metana). Berputar miring 98 derajat - seperti menggelinding! Punya 27 bulan & cincin tipis.",
        "Uranus berputar hampir horizontal! Kutubnya menghadap Matahari. 1 musim = 21 tahun Bumi - bayangkan musim dingin 21 tahun!"
    };
    
    // 9 = NEPTUNUS / NEPTUNE
    planets[9] = {
        "Neptunus (Neptune)",
        "49,244 km",
        "1.024 x 10^26 kg (17x Bumi)",
        "4.5 miliar km dari Matahari",
        "16.1 jam",
        "164.8 tahun Bumi",
        "-201 C (rata-rata)",
        "Planet terjauh. Biru tua karena metana. Angin terkencang di tata surya (2,100 km/jam). Great Dark Spot: badai raksasa.",
        "Ditemukan lewat matematika, bukan teleskop! Sejak ditemukan 1846, baru 1 kali menyelesaikan orbit penuh di 2011."
    };
    
    return planets;
}

#endif // PLANETINFO_H