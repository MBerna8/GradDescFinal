#ifndef FUNCTION_H
#define FUNCTION_H
class Function{
    private:
    double x;
    double y;
    ExprTk symbol_table <double>;
    ExprTk expression <double>;

    public:
    bool compile(const std::string);
    double value(double x, double y);
    double gradient(double x, double y);
};

#endif //FUNCTION_H