#include <gtest/gtest.h>

#include <numbers>
#include <sstream>
#include <string>

#include "Capacitor.h"
#include "ComponentArray.h"
#include "Inductor.h"
#include "Resistor.h"

TEST(MetricTest, ResistorMetricIsR) {
    Component::setFrequency(50.0);
    Resistor r(100.0, 5.0);
    EXPECT_NEAR(r.metric(), 100.0, Component::EPS);
}

TEST(MetricTest, CapacitorMetricIsInverseOmegaC) {
    Component::setFrequency(50.0);
    Capacitor c(1e-4, true);
    EXPECT_NEAR(c.metric(), 1.0 / (2 * std::numbers::pi * 50.0 * 1e-4), Component::EPS);
}

TEST(MetricTest, InductorMetricIsOmegaL) {
    Component::setFrequency(50.0);
    Inductor l(0.5, false);
    EXPECT_NEAR(l.metric(), 2 * std::numbers::pi * 50.0 * 0.5, Component::EPS);
}

TEST(SpecificMethodTest, ToleranceElectrolyticAirCore) {
    Resistor r(100.0, 5.0);
    EXPECT_NEAR(r.tolerance(), 5.0, Component::EPS);
    Capacitor c(1e-4, true);
    EXPECT_TRUE(c.isElectrolytic());
    Inductor l(0.5, true);
    EXPECT_TRUE(l.isAirCore());
}

TEST(DynamicCastTest, CorrectAndWrongType) {
    Component* c = new Capacitor(1e-4, false);
    EXPECT_NE(dynamic_cast<Capacitor*>(c), nullptr);
    EXPECT_EQ(dynamic_cast<Resistor*>(c), nullptr);
    delete c;
}

TEST(CollectionTest, TotalMetricAndCountByType) {
    ComponentArray arr;
    arr.add(new Resistor(100.0, 1.0));
    arr.add(new Resistor(200.0, 1.0));
    arr.add(new Inductor(0.1, false));
    EXPECT_NEAR(arr.totalMetric(), 300.0 + arr[2].metric(), Component::EPS);
    auto counts = arr.countByType();
    EXPECT_EQ(counts.resistors, 2);
    EXPECT_EQ(counts.capacitors, 0);
    EXPECT_EQ(counts.inductors, 1);
}

TEST(IoTest, OutputContainsNameAndFields) {
    Capacitor c(1e-4, true);
    std::ostringstream os;
    os << c;
    EXPECT_NE(os.str().find("Capacitor"), std::string::npos);
    EXPECT_NE(os.str().find("polar=1"), std::string::npos);
}

TEST(IoTest, ReadGivesExpectedMetric) {
    Component::setFrequency(50.0);
    Resistor r;
    std::istringstream is("150 2");
    is >> r;
    EXPECT_NEAR(r.metric(), 150.0, Component::EPS);
}

TEST(EqualityTest, MetricEquality) {
    Resistor a(100.0, 1.0), b(100.0, 5.0), c(200.0, 1.0);
    EXPECT_TRUE(a == b);
    EXPECT_TRUE(a != c);
}

TEST(CastTest, DoubleCastReturnsMetric) {
    Inductor l(0.5, false);
    EXPECT_NEAR(static_cast<double>(l), l.metric(), Component::EPS);
}

TEST(CollectionTest, Empty) {
    ComponentArray arr;
    EXPECT_EQ(arr.size(), 0);
    EXPECT_NEAR(arr.totalMetric(), 0.0, Component::EPS);
}

TEST(BoundaryTest, ZeroValuesGiveZeroImpedance) {
    Component::setFrequency(50.0);
    Resistor r(0.0, 1.0);
    Inductor l(0.0, true);
    EXPECT_NEAR(r.metric(), 0.0, Component::EPS);
    EXPECT_NEAR(l.metric(), 0.0, Component::EPS);
}

TEST(BoundaryTest, NegativeToleranceIsStored) {
    Resistor r(100.0, -1.0);
    EXPECT_NEAR(r.tolerance(), -1.0, Component::EPS);
}
