#ifndef ALIENS_HPP_
    #define ALIENS_HPP_

    #include "IDisplayModule.hpp"

class Aliens {
    public:
        enum Kind {CRAB, SQUID};
        void draw(IDisplayModule &dsp, double time) const;
        void drawAlien(IDisplayModule &dsp, Kind kind, double x, double y, double time) const;
};

#endif /* !ALIENS_HPP_ */
