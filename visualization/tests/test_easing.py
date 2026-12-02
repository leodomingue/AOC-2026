import pytest
from aocviz.easing import interpolate, ease, back_out, bezier

#TESTING INTERPOLATE
def test_interporlate_returns_endpoints_at_bounds():
    assert interpolate(10, 20, 0.0) == pytest.approx(10.0)
    assert interpolate(10, 20, 1.0) == pytest.approx(20.0)

def test_interporlate_returns_midpoint_at_half():
    assert interpolate(10, 20, 0.5) == pytest.approx(15.0)

def test_interporlate_interpolates_backwards():
    assert interpolate(20, 10, 0.25) == pytest.approx(17.5)
    
def test_ease_returns_endpoints_at_bounds():
    assert ease(0.0) == pytest.approx(0.0)
    assert ease(1.0) == pytest.approx(1.0)

#TESTING EASE
def test_ease_is_symmetric_at_midpoint():
    assert ease(0.5) == pytest.approx(0.5)
    assert ease(0.25) + ease(0.75) == pytest.approx(1.0)

def test_ease_starts_slower_than_linear():
    assert ease(0.1) < 0.1
    assert ease(0.9) > 0.9
    

#TESTING BACK_OUT
    
def test_back_out_starts_at_zero_and_ends_at_one():
    assert back_out(0.0) == pytest.approx(0.0)
    assert back_out(1.0) == pytest.approx(1.0)

def test_back_out_overshoots_one_before_settling():
    samples = [back_out(t / 10) for t in range(1, 10)]
    assert max(samples) > 1.0
    
#TESTING BEZIER
    
def test_bezier_returns_endpoints_at_bounds():
    p0, p1, p2 = (0.0, 0.0), (50.0, 100.0), (100.0, 0.0)
    assert bezier(p0, p1, p2, 0.0) == pytest.approx(p0)
    assert bezier(p0, p1, p2, 1.0) == pytest.approx(p2)


def test_bezier_bends_toward_control_point_at_midpoint():
    p0, p1, p2 = (0.0, 0.0), (50.0, 100.0), (100.0, 0.0)
    x, y = bezier(p0, p1, p2, 0.5)
    assert x == pytest.approx(50.0)
    assert y > 0.0  
    assert y == pytest.approx(50.0)