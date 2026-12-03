/**
 * @file Function.hpp
 * @brief A function f : R^n -> R^m, with an optional derivative.
 */
#pragma once

#include <functional>
#include <memory>
#include <string>

#include "Types.hpp"

/**
 * @brief Abstract class: "something that can be evaluated at x".
 *
 * The solvers only know this interface. They do not know whether f is a
 * lambda, a table of values or a formula read from a file: these cases can
 * therefore be added later without changing the solvers.
 */
class Function {
public:
    /// @param inputSize  n, size of x
    /// @param outputSize m, size of f(x)
    Function(int inputSize, int outputSize);

    /// Virtual destructor: required when a derived object is destroyed
    /// through a pointer to the base class.
    virtual ~Function() = default;

    /// Evaluates f(x). "= 0": pure virtual method, each derived class must
    /// write it. operator() lets us write f(x) as in maths (it is a functor).
    virtual Vector operator()(const Vector &x) const = 0;

    /// Does the function provide its derivative? No by default.
    /// The solvers check it BEFORE starting to compute.
    virtual bool hasDerivative() const { return false; }

    /// Derivative of f at x: m x n Jacobian matrix (1 x 1 in the scalar case).
    /// By default, throws InputError.
    virtual Matrix derivative(const Vector &x) const;

    int inputSize() const { return inputSize_; }
    int outputSize() const { return outputSize_; }
    bool isScalar() const { return inputSize_ == 1 && outputSize_ == 1; }

private:
    int inputSize_;
    int outputSize_;
};

/**
 * @brief Function built from lambdas (course, week 7).
 *
 * std::function is a "box" that can hold a lambda, a functor or an ordinary
 * function with the right signature.
 */
class LambdaFunction : public Function {
public:
    using Value = std::function<Vector(const Vector &)>;
    using Derivative = std::function<Matrix(const Vector &)>;

    /// @param jacobian can be omitted (nullptr): no derivative.
    LambdaFunction(int inputSize, int outputSize, Value value, Derivative jacobian = nullptr);

    // "override": the compiler checks that we really replace a virtual
    // method of the base class.
    Vector operator()(const Vector &x) const override;
    bool hasDerivative() const override;
    Matrix derivative(const Vector &x) const override;

private:
    Value value_;
    Derivative derivative_;
};

/// Shortcut for the scalar case: we give double -> double lambdas.
/// Returns a unique_ptr: the caller becomes the owner of the object, which
/// will be destroyed automatically (no delete to write).
std::unique_ptr<Function> makeScalarFunction(std::function<double(double)> f,
                                             std::function<double(double)> df = nullptr);

/// Evaluates a scalar function on a plain double.
double evaluateScalar(const Function &f, double x);

/// Throws InputError if f is not scalar.
void requireScalar(const Function &f, const std::string &methodName);
