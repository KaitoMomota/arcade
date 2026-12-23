#ifndef LOGO_HPP_
    #define LOGO_HPP_

    #include "IDisplayModule.hpp"

class Logo {
    public:
        void draw(IDisplayModule &dsp, double time) const;
    private:
        void drawPixel(IDisplayModule &dsp, double x, double y, Color::ColorID color) const;
        Color::ColorID getColor(int x, int y, double time) const;
};

#endif /* !LOGO_HPP_ */
