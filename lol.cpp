#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <stdexcept>
#include <algorithm>

template<class T>
class MyPipeline {
private:
    struct Step {
        std::string name;
        std::function<T(T)> func;
    };
    std::vector<Step> steps;

public:
    MyPipeline() = default;

    size_t size() const { return steps.size(); }
    bool empty() const { return steps.empty(); }
    void clear() { steps.clear(); }

    template<class F>
    void addStep(const std::string& name, F func) {
        if (name.empty())
            throw std::invalid_argument("Имя шага не может быть пустым");
        steps.push_back({name, std::function<T(T)>(func)});
    }

    void removeStep(size_t index) {
        if (index >= steps.size())
            throw std::out_of_range("Неверный индекс шага");
        steps.erase(steps.begin() + index);
    }

    T run(T value) const {
        T result = value;
        for (const auto& step : steps)
            result = step.func(result);
        return result;
    }

    std::vector<T> trace(T value) const {
        std::vector<T> traceValues;
        T current = value;
        for (const auto& step : steps) {
            current = step.func(current);
            traceValues.push_back(current);
        }
        return traceValues;
    }

    friend std::ostream& operator<<(std::ostream& os, const MyPipeline<T>& pipeline) {
        os << "Конвейер MyPipeline содержит " << pipeline.size() << " шаг(ов):\n";
        for (size_t i = 0; i < pipeline.steps.size(); ++i)
            os << i << ") " << pipeline.steps[i].name << "\n";
        return os;
    }
};

int main() {
    std::cout << "=== Коммит 1: базовая реализация класса ===\n";
    MyPipeline<int> pipeline;
    std::cout << "Размер конвейера: " << pipeline.size() << "\n";
    std::cout << "Пуст? " << (pipeline.empty() ? "да" : "нет") << "\n";
    return 0;
}