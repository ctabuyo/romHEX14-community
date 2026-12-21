#include "CanonicalSignal.h"
#include <QCoreApplication>

namespace datalog {

const char *signalNameSource(Signal s)
{
    switch (s) {
    case Signal::Time:                    return QT_TRANSLATE_NOOP("Datalog", "Time");
    case Signal::EngineRpm:               return QT_TRANSLATE_NOOP("Datalog", "Engine RPM");
    case Signal::EngineTorque:            return QT_TRANSLATE_NOOP("Datalog", "Engine torque");
    case Signal::EngineTorqueSetpoint:    return QT_TRANSLATE_NOOP("Datalog", "Engine torque setpoint");
    case Signal::IntakeManifoldPressure:  return QT_TRANSLATE_NOOP("Datalog", "Boost (intake mfd)");
    case Signal::BoostSetpoint:           return QT_TRANSLATE_NOOP("Datalog", "Boost setpoint");
    case Signal::AmbientPressure:         return QT_TRANSLATE_NOOP("Datalog", "Ambient pressure");
    case Signal::LambdaActual:            return QT_TRANSLATE_NOOP("Datalog", "Lambda actual");
    case Signal::LambdaTarget:            return QT_TRANSLATE_NOOP("Datalog", "Lambda target");
    case Signal::LambdaController:        return QT_TRANSLATE_NOOP("Datalog", "Lambda controller");
    case Signal::IntakeAirTemp:           return QT_TRANSLATE_NOOP("Datalog", "Intake air temp");
    case Signal::CoolantTemp:             return QT_TRANSLATE_NOOP("Datalog", "Coolant temp");
    case Signal::OilTemp:                 return QT_TRANSLATE_NOOP("Datalog", "Oil temp");
    case Signal::OilPressure:             return QT_TRANSLATE_NOOP("Datalog", "Oil pressure");
    case Signal::ThrottlePosition:        return QT_TRANSLATE_NOOP("Datalog", "Throttle");
    case Signal::AcceleratorPedal:        return QT_TRANSLATE_NOOP("Datalog", "Accelerator pedal");
    case Signal::RailPressureActual:      return QT_TRANSLATE_NOOP("Datalog", "Rail pressure (actual)");
    case Signal::RailPressureSetpoint:    return QT_TRANSLATE_NOOP("Datalog", "Rail pressure (setpoint)");
    case Signal::FuelLowPressureSetpoint: return QT_TRANSLATE_NOOP("Datalog", "Fuel low pressure setpoint");
    case Signal::InjectionDuration:       return QT_TRANSLATE_NOOP("Datalog", "Injection duration");
    case Signal::LongTermFuelTrim:        return QT_TRANSLATE_NOOP("Datalog", "Long term fuel trim");
    case Signal::ShortTermFuelTrim:       return QT_TRANSLATE_NOOP("Datalog", "Short term fuel trim");
    case Signal::IgnitionTimingOut:       return QT_TRANSLATE_NOOP("Datalog", "Ignition timing");
    case Signal::KnockRetardCyl:          return QT_TRANSLATE_NOOP("Datalog", "Knock retard");
    case Signal::KnockFlag:               return QT_TRANSLATE_NOOP("Datalog", "Knock detected");
    case Signal::MisfireCounter:          return QT_TRANSLATE_NOOP("Datalog", "Misfire counter");
    case Signal::WastegatePos:            return QT_TRANSLATE_NOOP("Datalog", "Wastegate");
    case Signal::MassAirFlow:             return QT_TRANSLATE_NOOP("Datalog", "MAF");
    case Signal::MassAirFlowSetpoint:     return QT_TRANSLATE_NOOP("Datalog", "MAF setpoint");
    case Signal::RelativeLoad:            return QT_TRANSLATE_NOOP("Datalog", "Relative load");
    case Signal::Gear:                    return QT_TRANSLATE_NOOP("Datalog", "Gear");
    case Signal::ExhaustGasTemp:          return QT_TRANSLATE_NOOP("Datalog", "Exhaust temp");
    case Signal::VehicleSpeed:            return QT_TRANSLATE_NOOP("Datalog", "Speed");
    case Signal::ProtectionActive:        return QT_TRANSLATE_NOOP("Datalog", "Engine protection active");
    case Signal::Unknown:                 return QT_TRANSLATE_NOOP("Datalog", "(unknown)");
    }
    return QT_TRANSLATE_NOOP("Datalog", "(unknown)");
}

const char *signalCategorySource(Signal s)
{
    switch (s) {
    case Signal::EngineRpm:
    case Signal::EngineTorque:
    case Signal::EngineTorqueSetpoint:
    case Signal::CoolantTemp:
    case Signal::OilTemp:
    case Signal::OilPressure:
        return QT_TRANSLATE_NOOP("Datalog", "Engine");
    case Signal::IntakeManifoldPressure:
    case Signal::BoostSetpoint:
    case Signal::AmbientPressure:
    case Signal::WastegatePos:
    case Signal::IntakeAirTemp:
    case Signal::MassAirFlow:
    case Signal::MassAirFlowSetpoint:
    case Signal::RelativeLoad:
        return QT_TRANSLATE_NOOP("Datalog", "Boost & Air");
    case Signal::LambdaActual:
    case Signal::LambdaTarget:
    case Signal::LambdaController:
    case Signal::ExhaustGasTemp:
    case Signal::LongTermFuelTrim:
    case Signal::ShortTermFuelTrim:
        return QT_TRANSLATE_NOOP("Datalog", "Lambda & Exhaust");
    case Signal::IgnitionTimingOut:
    case Signal::KnockRetardCyl:
    case Signal::KnockFlag:
    case Signal::MisfireCounter:
    case Signal::ProtectionActive:
        return QT_TRANSLATE_NOOP("Datalog", "Ignition");
    case Signal::RailPressureActual:
    case Signal::RailPressureSetpoint:
    case Signal::FuelLowPressureSetpoint:
    case Signal::InjectionDuration:
        return QT_TRANSLATE_NOOP("Datalog", "Fuel");
    case Signal::ThrottlePosition:
    case Signal::AcceleratorPedal:
    case Signal::Gear:
    case Signal::VehicleSpeed:
    case Signal::Time:
    case Signal::Unknown:
        return QT_TRANSLATE_NOOP("Datalog", "Aux");
    }
    return QT_TRANSLATE_NOOP("Datalog", "Aux");
}

QString signalName(Signal s)
{
    return QCoreApplication::translate("Datalog", signalNameSource(s));
}

QString signalCategory(Signal s)
{
    return QCoreApplication::translate("Datalog", signalCategorySource(s));
}

} // namespace datalog
