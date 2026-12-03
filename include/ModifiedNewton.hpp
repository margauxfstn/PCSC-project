/**
 * @file ModifiedNewton.hpp
 * @brief Modified Newton: the derivative is frozen after the first iteration.
 */
#pragma once

#include <optional>
#include <string>

#include "Newton.hpp"

/**
 * @brief Like Newton, but A = f'(x_0) for all iterations.
 *
 * Each iteration is cheaper, but convergence becomes linear.
 */
class ModifiedNewton : public Newton {
public:
    using Newton::Newton; // same constructors as Newton

    std::string name() const override { return "modified Newton"; }

protected:
    void prepare(const Function &f) override;
    Matrix iterationMatrix(const Function &f, const Vector &x) override;

private:
    std::optional<Matrix> frozen_; ///< empty until it has been computed
};
