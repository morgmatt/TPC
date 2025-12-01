#include "RooPolya.h"
#include "RooMath.h"
#include "TMath.h"

ClassImp(RooPolya)

RooPolya::RooPolya(const char *name, const char *title,
                   RooAbsReal& _x,
                   RooAbsReal& _k,
                   RooAbsReal& _theta)
    : RooAbsPdf(name, title),
      x("x", "Observable", this, _x),
      k("k", "Polya shape", this, _k),
      theta("theta", "Polya scale", this, _theta)
{}


RooPolya::RooPolya(const RooPolya& other, const char *name)
    : RooAbsPdf(other, name),
      x("x", this, other.x),
      k("k", this, other.k),
      theta("theta", this, other.theta)
{}


TObject* RooPolya::clone(const char* newname) const {
    return new RooPolya(*this, newname);
}


Double_t RooPolya::evaluate() const {
    double xx = x;
    double kk = k;
    double th = theta;

    // Check parameters validity
    if (xx <= 0.0) return 0.0;
    if (xx < 1.0e-10) xx = 1.0e-10; // Avoid issues at x=0
    double val =
        TMath::Power(xx, kk - 1.0) *
        TMath::Exp(-xx / th) /
        (TMath::Gamma(kk) * TMath::Power(th, kk));

    return val;
}

