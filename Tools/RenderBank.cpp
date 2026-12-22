// Renders every factory preset with a phrase that suits its category and prints
//   name <tab> loudness dB <tab> peak <tab> tail-after-release dB <tab> feature vector
#include "../Tests/TestKit.h"
#include <fstream>
#include <sstream>
using namespace mpx; using namespace tk;
int main (int argc, char** argv)
{
    std::ifstream in (argv[1]); std::string line; const bool feats = argc > 2;
    while (std::getline (in, line))
    {
        std::istringstream ls (line); std::string name, cat, kv; std::getline (ls, name, '\t'); std::getline (ls, cat, '\t');
        Rig r (48000, 512); r.p = defaultParams(); r.tr.bpm = 112;
        while (std::getline (ls, kv, ';')) { const auto e = kv.find ('='); const int i = paramIndex (kv.substr (0, e)); if (i < 0) return 1; r.p[(size_t) i] = std::stof (kv.substr (e + 1)); }
        std::vector<int> notes; const bool low = cat == "Vintage Bass", mono = cat == "Vintage Leads" || r.p[P::voiceMode] == 0 || r.p[P::voiceMode] == 6 || r.p[P::voiceMode] == 4;
        if (low) notes = { 36 }; else if (mono && r.p[P::arpOn] < .5f) notes = { 60 }; else notes = { 48, 60, 63, 67 };
        for (int n : notes) { r.on (0, n, 96); r.off (2.6, n); }
        r.run (4.0);
        std::vector<float> x (r.L.size()); OnePole hp; hp.setHz (70, 48000); for (size_t i = 0; i < x.size(); ++i) x[i] = hp.hp (0.5f * (r.L[i] + r.R[i]));
        std::vector<float> s (r.L.size()); for (size_t i = 0; i < s.size(); ++i) s[i] = 0.5f * (r.L[i] - r.R[i]);
        double loud = 0, pk = 0; for (size_t a = 0; a + 19200 < x.size(); a += 4800) loud = std::max (loud, std::hypot (rms (x, a, a + 19200), rms (s, a, a + 19200)));
        for (size_t i = 0; i < x.size(); ++i) pk = std::max ({ pk, (double) std::abs (r.L[i]), (double) std::abs (r.R[i]) });
        std::printf ("%s\t%.2f\t%.3f\t%.1f\t", name.c_str(), db (loud), pk, db (rms (x, 170000, 190000)));
        if (feats)
            for (int seg = 0; seg < 5; ++seg)
            {
                auto m = spectrum (x, (size_t) (seg * 28000 + 200), 16384); 
                for (double f0 = 55; f0 < 14000; f0 *= 1.4142) { double e = 0; for (size_t k = (size_t) (f0 / 24000 * m.size()); k < (size_t) (f0 * 1.4142 / 24000 * m.size()); ++k) e += m[k] * m[k]; std::printf ("%.1f ", std::max (-90.0, 10 * std::log10 (e + 1e-12) - db (loud))); }
                std::printf ("%.1f ", 20 * std::min (1.0, rms (s, (size_t) seg * 28000, (size_t) seg * 28000 + 16384) / (loud + 1e-9)));
            }
        std::printf ("\n"); std::fflush (stdout);
    }
}
