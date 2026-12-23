#ifndef STARFIELD_HPP_
    #define STARFIELD_HPP_

    #include <vector>
    #include "IDisplayModule.hpp"

class Starfield {
    public:
        Starfield();
        void draw(IDisplayModule &dsp, double time) const;
    private:
        struct Star {
            double x;
            double y;
            double speed;
        };
        std::vector<Star> stars;
};

#endif /* !STARFIELD_HPP_ */
