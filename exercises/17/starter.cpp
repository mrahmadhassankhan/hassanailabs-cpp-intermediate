// Exercise 17: a Router owns several practice models through
// std::unique_ptr, like an app that can switch between local models.
//   TODO 1: add(m) moves the model into models_
//   TODO 2: ask(name, prompt) returns the reply of the model called
//           name, or "no model called <name>"
//   TODO 3: take(name) removes that model from the router and returns
//           it, so the caller becomes the owner (nullptr if not found)
// Model::alive counts the models that exist, so the check sees leaks.
// Then run:  python3 check.py
#include <cctype>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Model {
    inline static int alive = 0;  // how many models exist right now
    Model() { alive++; }
    virtual ~Model() { alive--; }
    virtual std::string name() const = 0;
    virtual std::string reply(const std::string& prompt) const = 0;
};

// Two practice models: no internet and no API key
struct EchoModel : Model {
    std::string name() const override { return "echo"; }
    std::string reply(const std::string& p) const override { return p; }
};

struct UpperModel : Model {
    std::string name() const override { return "upper"; }
    std::string reply(const std::string& p) const override {
        std::string out = p;
        for (char& c : out) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        return out;
    }
};

// The router owns its models: one unique_ptr per model, in a vector.
// It has no destructor: the vector and the unique_ptrs clean up.

class Router {
public:
    void add(std::unique_ptr<Model> m) {
        (void)m;  // TODO 1: move m into models_ (it cannot be copied)
    }

    std::string ask(const std::string& name, const std::string& prompt) const {
        // TODO 2: loop over models_ by reference, and return reply(prompt)
        (void)prompt;  // of the model whose name() is name
        return "no model called " + name;
    }
    std::unique_ptr<Model> take(const std::string& name) {
        // TODO 3: find the model whose name() is name, at index i.
        //         Move it out of models_[i] into a local unique_ptr,
        //         erase the empty slot (models_.begin() + i), and
        //         return the local unique_ptr.
        (void)name;

        return nullptr;
    }
    std::size_t count() const { return models_.size(); }
private:
    std::vector<std::unique_ptr<Model>> models_;
};

int main() {
    {
        Router router;
        router.add(std::make_unique<EchoModel>());
        router.add(std::make_unique<UpperModel>());
        std::cout << router.ask("upper", "hello") << "\n";
        std::unique_ptr<Model> mine = router.take("echo");
        std::cout << "router has " << router.count() << ", alive " << Model::alive << "\n";
    }
    std::cout << "alive after: " << Model::alive << "\n";
}
