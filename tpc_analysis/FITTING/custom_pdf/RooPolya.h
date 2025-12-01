#ifndef ROOPOLYA_H
#define ROOPOLYA_H

#include "RooAbsPdf.h"
#include "RooRealProxy.h"
#include "RooAbsReal.h"

// RooPolya: Probability Density Function implementing the Polya (Gamma) distribution
// Formula:
//    f(x; k, theta) = (x^(k-1) * exp(-x/theta)) / (Gamma(k) * theta^k)   for x > 0
// where k > 0 is the shape parameter and theta > 0 is the scale parameter.
// Gamma(k) is the gamma function evaluated at k.

class RooPolya : public RooAbsPdf {
public:
    RooPolya() {}

    RooPolya(const char *name, const char *title,
             RooAbsReal& _x,
             RooAbsReal& _k,
             RooAbsReal& _theta);

    RooPolya(const RooPolya& other, const char* name = 0);
    virtual TObject* clone(const char* newname) const override;

    inline virtual ~RooPolya() {}

protected:
    RooRealProxy x;      // variable
    RooRealProxy k;      // shape parameter
    RooRealProxy theta;  // scale parameter

    Double_t evaluate() const override;

public:
    ClassDefOverride(RooPolya,1)
};

#endif // ROOPOLYA_H
