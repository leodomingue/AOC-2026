import numpy

Point = tuple[float, float]

def interpolate(start: float, end: float, t: float) -> float:
    """Linearly interpolate between `start` and `end` by factor `t`"""
    return start + (end - start) * t
    
def ease(t: float) -> float:
    """Symmetric smoothstep ease-in-out curve clamped to [0.0, 1.0]"""
    t = max(0.0, min(1.0, t))
    return t * t * (3.0 - 2.0 * t)

def back_out(t: float, overshoot: float = 1.70158) -> float:
    """Ease-out curve that slightly overshoots 1.0 before settling back"""
    t = max(0.0, min(1.0, t))
    t -= 1.0
    return 1.0 + t * t * ((overshoot + 1.0) * t + overshoot)

def bezier(p0: Point, p1: Point, p2: Point, t: float) -> Point:
    """Quadratic Bezier interpolation from `p0` to `p2` pulled toward control point `p1`"""
    t = max(0.0, min(1.0, t))
    u = 1.0 - t
    x = u * u * p0[0] + 2.0 * u * t * p1[0] + t * t * p2[0]
    y = u * u * p0[1] + 2.0 * u * t * p1[1] + t * t * p2[1]
    return (x, y)