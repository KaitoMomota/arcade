#include <dlfcn.h>
#include "loader/Loadable.hpp"

Loadable::Loadable(const std::filesystem::path &p) : _p(p)
{
    this->dl = dlopen(p.c_str(), RTLD_LAZY | RTLD_LOCAL);
}

const std::filesystem::path &Loadable::getPath() const
{
    return this->_p;
}

Loadable::~Loadable()
{
    this->close();
}

bool Loadable::isOpen() const
{
    return this->dl != 0;
}

void *Loadable::resolve(const std::string &symbol) const
{
    return dlsym(this->dl, symbol.c_str());
}

const char *Loadable::getError() const
{
    return dlerror();
}

void Loadable::close()
{
    if (this->isOpen())
        dlclose(this->dl);
    this->dl = 0;
}
