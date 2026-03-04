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
    try {
        std::cout << "=== Демонстрация MyPipeline<int> ===\n";
        MyPipeline<int> intPipeline;
        intPipeline.addStep("прибавить 10", [](int x) { return x + 10; });
        intPipeline.addStep("умножить на 2", [](int x) { return x * 2; });
        intPipeline.addStep("вычесть 5", [](int x) { return x - 5; });
        std::cout << intPipeline;

        int входноеЗначение = 7;
        std::cout << "\nrun(" << входноеЗначение << ") = " 
                  << intPipeline.run(входноеЗначение) << "\n";

        std::vector<int> результатыТрассировки = intPipeline.trace(входноеЗначение);
        std::cout << "trace(" << входноеЗначение << "): ";
        for (size_t i = 0; i < результатыТрассировки.size(); ++i) {
            std::cout << результатыТрассировки[i];
            if (i + 1 < результатыТрассировки.size()) 
                std::cout << " -> ";
        }
        std::cout << "\n\n";

        std::cout << "=== Демонстрация MyPipeline<std::string> ===\n";
        MyPipeline<std::string> stringPipeline;
        stringPipeline.addStep("добавить префикс", 
            [](std::string s) { return "Привет, " + s; });
        stringPipeline.addStep("в верхний регистр", 
            [](std::string s) {
                std::transform(s.begin(), s.end(), s.begin(), ::toupper);
                return s;
            });
        stringPipeline.addStep("добавить восклицание", 
            [](std::string s) { return s + "!"; });

        std::string входнаяСтрока = "мир";
        std::cout << "run(\"" << входнаяСтрока << "\") = \"" 
                  << stringPipeline.run(входнаяСтрока) << "\"\n\n";

        std::cout << "=== Демонстрация исключения (out_of_range) ===\n";
        MyPipeline<double> фиктивныйКонвейер;
        фиктивныйКонвейер.addStep("фиктивный шаг", [](double x) { return x; });
        try {
            фиктивныйКонвейер.removeStep(100);
        } catch (const std::out_of_range& e) {
            std::cout << "Перехвачено std::out_of_range: " << e.what() << "\n";
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Непредвиденная ошибка: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}