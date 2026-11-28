// Test des DSP-Kerns: g++ -std=c++17 -O2 -o enginetest tests/EngineTest.cpp Source/Engine.cpp && ./enginetest
#include "../Source/Engine.h"
#include <cstdio>
#include <cstdlib>
#include <random>

static int fails = 0;
#define CHECK(c, msg) do { if (! (c)) { std::printf ("FAIL: %s\n", msg); ++fails; } else std::printf ("ok:   %s\n", msg); } while (0)

static DubParams plain()
{
    DubParams p;
    p.pingPong = false; p.feedback = 0.0f; p.driveDb = 0.0f; p.satOutDb = 0.0f; p.lfoAmount = 0.0f;
    p.afFreq = 1000.0f; p.afQ = 0.5f; p.delFilterWidth = 9.0f; p.mix = 100.0f;
    return p;
}

int main()
{
    const double fs = 48000.0;

    // 1. Delay-Zeit: Impuls bei 120 BPM, 3/16 = 375 ms; das Echo kommt nach 375 ms + Latenz (+ Filter-Gruppenlaufzeit)
    {
        DubEngine e; e.prepare (fs);
        DubParams p = plain();
        p.timeMode = 1; p.bpm = 120.0f; p.divL = 2; p.travel = 2;
        const int N = (int) (fs * 1.0);
        std::vector<float> l ((size_t) N, 0.0f), r = l;
        l[0] = r[0] = 1.0f;
        for (int i = 0; i < N; i += 256) e.process (&l[(size_t) i], &r[(size_t) i], std::min (256, N - i), p);
        int best = 0; float bv = 0.0f;
        for (int i = 0; i < N; ++i) if (std::fabs (l[(size_t) i]) > bv) { bv = std::fabs (l[(size_t) i]); best = i; }
        const double ms = best * 1000.0 / fs;
        std::printf ("      Echo bei %.1f ms (Ziel 375 + 3 Latenz)\n", ms);
        CHECK (ms > 370.0 && ms < 395.0, "Delay-Zeit 3/16 bei 120 BPM");
    }

    // 2. Ping Pong: Echos wechseln die Seite
    {
        DubEngine e; e.prepare (fs);
        DubParams p = plain();
        p.pingPong = true; p.feedback = 90.0f; p.timeMode = 2; p.msL = 100.0f; p.travel = 2; p.delFilterWidth = 9.0f;
        const int N = (int) (fs * 0.6);
        std::vector<float> l ((size_t) N, 0.0f), r = l;
        l[0] = r[0] = 1.0f;
        for (int i = 0; i < N; i += 256) e.process (&l[(size_t) i], &r[(size_t) i], std::min (256, N - i), p);
        auto energy = [&] (const std::vector<float>& v, double a, double b)
        { double s = 0; for (int i = (int) (a * fs); i < (int) (b * fs); ++i) s += v[(size_t) i] * v[(size_t) i]; return s; };
        const double l1 = energy (l, 0.095, 0.125), r1 = energy (r, 0.095, 0.125);
        const double l2 = energy (l, 0.195, 0.225), r2 = energy (r, 0.195, 0.225);
        std::printf ("      Echo1 L %.3g R %.3g | Echo2 L %.3g R %.3g\n", l1, r1, l2, r2);
        CHECK (l1 > 10 * r1 && r2 > 10 * l2, "Ping Pong wechselt L -> R");
    }

    // 3. Stabilitaet: Feedback 200 %, Rauschen, alle Sattigungen und Travel-Modi, Ausgang <= 0 dBFS und kein NaN
    {
        std::mt19937 rng (1);
        std::uniform_real_distribution<float> d (-0.5f, 0.5f);
        bool ok = true; float worst = 0.0f;
        for (int sat = 0; sat < 5; ++sat)
            for (int travel = 0; travel < 3; ++travel)
            {
                DubEngine e; e.prepare (fs);
                DubParams p;
                p.feedback = 200.0f; p.satType = sat; p.travel = travel; p.driveDb = 30.0f; p.satOutDb = 0.0f;
                p.modDepth = 50.0f; p.timeMode = 1; p.bpm = 128.0f;
                std::vector<float> l (512), r (512);
                for (int blk = 0; blk < 1000; ++blk)
                {
                    if (blk % 150 == 0) p.divL = (p.divL + 3) % 8;   // Zeit aendern waehrend es laeuft
                    for (int i = 0; i < 512; ++i) { l[(size_t) i] = d (rng); r[(size_t) i] = d (rng); }
                    e.process (l.data(), r.data(), 512, p);
                    for (int i = 0; i < 512; ++i)
                    {
                        if (! std::isfinite (l[(size_t) i]) || ! std::isfinite (r[(size_t) i])) ok = false;
                        worst = std::max (worst, std::max (std::fabs (l[(size_t) i]), std::fabs (r[(size_t) i])));
                    }
                }
            }
        std::printf ("      hoechster Pegel %.4f\n", worst);
        CHECK (ok, "kein NaN / Inf bei Feedback 200 %");
        CHECK (worst <= 1.001f, "Limiter haelt 0 dBFS");
    }

    // 4. Mix 0 = Eingang, um die Latenz verzoegert
    {
        DubEngine e; e.prepare (fs);
        DubParams p; p.mix = 0.0f;
        std::vector<float> l (4096), r (4096);
        for (int i = 0; i < 4096; ++i) l[(size_t) i] = r[(size_t) i] = std::sin (0.05f * (float) i) * 0.5f;
        const auto ref = l;
        for (int i = 0; i < 4096; i += 256) e.process (&l[(size_t) i], &r[(size_t) i], 256, p);
        const int lat = e.getLatencySamples();
        double err = 0;
        for (int i = lat; i < 4096; ++i) err += std::fabs (l[(size_t) i] - ref[(size_t) (i - lat)]);
        CHECK (err < 1e-3, "Mix 0 = Eingang (mit Latenz)");
    }

    // 5. Repitch: bei Zeitaenderung gleitet die Tonhoehe, Jump nicht (Test: Sinus, Zeit wird kuerzer -> Frequenz steigt)
    {
        auto run = [&] (int travel)
        {
            DubEngine e; e.prepare (fs);
            DubParams p = plain();
            p.timeMode = 2; p.msL = 400.0f; p.travel = travel; p.delFilterWidth = 9.0f; p.delFilterFreq = 1000.0f;
            const int N = (int) (fs * 1.5);
            std::vector<float> l ((size_t) N), r ((size_t) N);
            for (int i = 0; i < N; ++i) l[(size_t) i] = r[(size_t) i] = 0.3f * std::sin (2.0 * 3.14159265 * 500.0 * i / fs);
            for (int i = 0; i < N; i += 128)
            {
                if (i >= (int) (fs * 0.7)) p.msL = 200.0f;
                e.process (&l[(size_t) i], &r[(size_t) i], std::min (128, N - i), p);
            }
            // Nulldurchgaenge im Fenster direkt nach der Aenderung zaehlen
            int zc = 0; const int a = (int) (fs * 0.72), b = (int) (fs * 0.78);
            for (int i = a + 1; i < b; ++i) if ((l[(size_t) i - 1] < 0) != (l[(size_t) i] < 0)) ++zc;
            return zc * fs / (2.0 * (b - a));
        };
        const double fr = run (0), fj = run (2);
        std::printf ("      Frequenz nach Zeitaenderung: Repitch %.0f Hz, Jump %.0f Hz\n", fr, fj);
        CHECK (fr > 600.0, "Repitch: Tonhoehe geht hoch beim Verkuerzen");
        CHECK (std::fabs (fj - 500.0) < 80.0, "Jump: Tonhoehe bleibt");
    }

    std::printf (fails ? "\n%d Test(s) fehlgeschlagen\n" : "\nalle Tests ok\n", fails);
    return fails ? 1 : 0;
}
