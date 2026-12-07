#ifndef SIMULATIONERROR_H
#define SIMULATIONERROR_H
#include <stdexcept>
class SimulationError : public std::runtime_error {
public: using std::runtime_error::runtime_error;
};
class InputError : public SimulationError {
public: using SimulationError::SimulationError;
};
class FileError : public SimulationError {
public: using SimulationError::SimulationError;
};
#endif
