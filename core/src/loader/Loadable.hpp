#ifndef LOADABLE_HPP_
    #define LOADABLE_HPP_

    #include <filesystem>

class Loadable {
    public:
        Loadable(const std::filesystem::path &p);
        ~Loadable();
        bool isOpen() const;
        void *resolve(const std::string &symbol) const;
        const char *getError() const;
        void close();
    private:
        void *dl = 0;
};

#endif /* !LOADABLE_HPP_ */
