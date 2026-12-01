/**
 * @file Function.hpp
 * @brief Une fonction f : R^n -> R^m, avec une dérivée facultative.
 */
#pragma once

#include <functional>
#include <memory>
#include <string>

#include "Types.hpp"

/**
 * @brief Classe abstraite : "quelque chose que l'on peut évaluer en x".
 *
 * Les solveurs ne connaissent que cette interface. Ils ne savent pas si f est
 * une lambda, un tableau de valeurs ou une formule lue dans un fichier : on
 * peut donc ajouter ces cas plus tard sans modifier les solveurs.
 */
class Function {
public:
    /// @param inputSize  n, taille de x
    /// @param outputSize m, taille de f(x)
    Function(int inputSize, int outputSize);

    /// Destructeur virtuel : obligatoire quand on détruit un objet fille à
    /// travers un pointeur sur la classe mère.
    virtual ~Function() = default;

    /// Évalue f(x). "= 0" : méthode virtuelle pure, chaque fille doit l'écrire.
    /// operator() permet d'écrire f(x) comme en maths (c'est un foncteur).
    virtual Vector operator()(const Vector &x) const = 0;

    /// La fonction fournit-elle sa dérivée ? Par défaut non.
    /// Les solveurs le vérifient AVANT de commencer à calculer.
    virtual bool hasDerivative() const { return false; }

    /// Dérivée de f en x : matrice jacobienne m x n (1 x 1 en scalaire).
    /// Par défaut, lève InputError.
    virtual Matrix derivative(const Vector &x) const;

    int inputSize() const { return inputSize_; }
    int outputSize() const { return outputSize_; }
    bool isScalar() const { return inputSize_ == 1 && outputSize_ == 1; }

private:
    int inputSize_;
    int outputSize_;
};

/**
 * @brief Fonction construite à partir de lambdas (cours, semaine 7).
 *
 * std::function est une "boîte" qui peut contenir une lambda, un foncteur ou
 * une fonction ordinaire ayant la bonne signature.
 */
class LambdaFunction : public Function {
public:
    using Value = std::function<Vector(const Vector &)>;
    using Derivative = std::function<Matrix(const Vector &)>;

    /// @param jacobian peut être omise (nullptr) : pas de dérivée.
    LambdaFunction(int inputSize, int outputSize, Value value, Derivative jacobian = nullptr);

    // "override" : le compilateur vérifie qu'on remplace bien une méthode
    // virtuelle de la classe mère.
    Vector operator()(const Vector &x) const override;
    bool hasDerivative() const override;
    Matrix derivative(const Vector &x) const override;

private:
    Value value_;
    Derivative derivative_;
};

/// Raccourci pour le cas scalaire : on donne des lambdas double -> double.
/// Retourne un unique_ptr : l'appelant devient propriétaire de l'objet, qui
/// sera détruit automatiquement (pas de delete à écrire).
std::unique_ptr<Function> makeScalarFunction(std::function<double(double)> f,
                                             std::function<double(double)> df = nullptr);

/// Évalue une fonction scalaire sur un simple double.
double evaluateScalar(const Function &f, double x);

/// Lève InputError si f n'est pas scalaire.
void requireScalar(const Function &f, const std::string &methodName);
