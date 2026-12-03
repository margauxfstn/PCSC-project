/**
 * @file Function.cpp
 * @brief Implementation of Function and LambdaFunction.
 */
#include "Function.hpp"

#include <utility>

#include "Exceptions.hpp"

Function::Function(int inputSize, int outputSize)
    : inputSize_(inputSize), outputSize_(outputSize) { // initializer list
    if (inputSize <= 0 || outputSize <= 0) {
        throw InputError("the dimensions of a function must be positive");
    }
}

Matrix Function::derivative(const Vector & /*x*/) const {
    // The parameter name is commented out because it is not used.
    throw InputError("this function does not provide a derivative");
}

LambdaFunction::LambdaFunction(int inputSize, int outputSize, Value value, Derivative jacobian)
    : Function(inputSize, outputSize), // the base constructor is called first
      value_(std::move(value)),        // std::move: transfer without copying
      derivative_(std::move(jacobian)) {
    if (!value_) {
        throw InputError("a LambdaFunction needs a function to evaluate");
    }
}

Vector LambdaFunction::operator()(const Vector &x) const {
    if (x.size() != inputSize()) {
        throw InputError("wrong size for the argument of the function");
    }
    return value_(x);
}

bool LambdaFunction::hasDerivative() const {
    // An empty std::function converts to "false".
    return static_cast<bool>(derivative_);
}

Matrix LambdaFunction::derivative(const Vector &x) const {
    if (!derivative_) {
        return Function::derivative(x); // throws the base class error
    }
    return derivative_(x);
}

std::unique_ptr<Function> makeScalarFunction(std::function<double(double)> f,
                                             std::function<double(double)> df) {
    if (!f) {
        throw InputError("a scalar function needs a function to evaluate");
    }
    // The double -> double function is "wrapped" in a vector function.
    // [f] is the capture: the lambda keeps a copy of f.
    LambdaFunction::Value value = [f](const Vector &x) -> Vector {
        return toVector(f(x(0)));
    };

    LambdaFunction::Derivative jacobian; // empty by default
    if (df) {
        jacobian = [df](const Vector &x) -> Matrix {
            return Matrix::Constant(1, 1, df(x(0)));
        };
    }
    // make_unique creates the object on the heap and returns a unique_ptr.
    return std::make_unique<LambdaFunction>(1, 1, std::move(value), std::move(jacobian));
}

double evaluateScalar(const Function &f, double x) { return f(toVector(x))(0); }

void requireScalar(const Function &f, const std::string &methodName) {
    if (!f.isScalar()) {
        throw InputError(methodName + " only works for scalar functions");
    }
}
