"""Ultrasonic Distance Alarm — wiring diagram matching ultrasonik_alarm.ino.
Same-named blue labels are connected. Run: pip install schemdraw && python wiring.py"""
import schemdraw
import schemdraw.elements as elm

schemdraw.config(fontsize=11, lw=1.2)
BLUE = '#1f4e9a'

def net(d, start, text, direction):
    line = getattr(elm.Line().at(start).length(1.4), direction)(); d += line
    d += elm.Dot(radius=0.07).at(line.end)
    d += elm.Label().at(line.end).label(text, loc=direction, fontsize=10, color=BLUE)

def vcc(d, start, direction):
    l = getattr(elm.Line().at(start).length(1.0), direction)(); d += l
    l2 = elm.Line().at(l.end).up().length(0.4); d += l2
    d += elm.Vdd().at(l2.end).right().label('+5V', fontsize=9)

def gnd(d, start, direction):
    l = getattr(elm.Line().at(start).length(1.0), direction)(); d += l
    l2 = elm.Line().at(l.end).down().length(0.4); d += l2
    d += elm.Ground().at(l2.end).right()

def module(d, xy, title, pins_top_down, side):
    pins = [elm.IcPin(name=p, side=side, anchorname='p_' + p) for p in reversed(pins_top_down)]
    ic = elm.Ic(pins=pins, edgepadH=0.5, pinspacing=1.0, w=3.2, lofst=0.15)
    d += ic.at(xy).right().label(title, 'top', fontsize=11)
    return ic.absanchors

with schemdraw.Drawing(show=False) as d:
    left = ['5V', 'GND']
    right = ['D3', 'D5', 'D6', 'D8', 'D9', 'D10']
    pins = ([elm.IcPin(name=p, side='left', anchorname='L_' + p) for p in reversed(left)] +
            [elm.IcPin(name=p, side='right', anchorname='R_' + p) for p in reversed(right)])
    uno = elm.Ic(pins=pins, w=4.0, pinspacing=1.0, edgepadH=0.6, lofst=0.15)
    d += uno.at((0, 0)).right().label('ARDUINO UNO R3', 'top', fontsize=13)
    A = uno.absanchors
    vcc(d, A['L_5V'], 'left'); gnd(d, A['L_GND'], 'left')
    for pin, name in [('D3', 'LED_R'), ('D5', 'LED_G'), ('D6', 'LED_B'),
                      ('D8', 'BUZZER'), ('D9', 'TRIG'), ('D10', 'ECHO')]:
        net(d, A['R_' + pin], name, 'right')

    m = module(d, (13, 3.0), 'HC-SR04', ['VCC', 'TRIG', 'ECHO', 'GND'], 'left')
    vcc(d, m['p_VCC'], 'left'); net(d, m['p_TRIG'], 'TRIG', 'left')
    net(d, m['p_ECHO'], 'ECHO', 'left'); gnd(d, m['p_GND'], 'left')

    m = module(d, (13, -3.5), 'RGB LED MODULE (common cathode)', ['R', 'G', 'B', '-'], 'left')
    net(d, m['p_R'], 'LED_R', 'left'); net(d, m['p_G'], 'LED_G', 'left')
    net(d, m['p_B'], 'LED_B', 'left'); gnd(d, m['p_-'], 'left')

    y = -8.5
    d += elm.Dot(radius=0.07).at((-1.0, y))
    d += elm.Label().at((-1.0, y)).label('BUZZER', loc='left', fontsize=10, color=BLUE)
    l0 = elm.Line().at((-1.0, y)).right().length(1.0); d += l0
    bz = elm.Speaker().at(l0.end).right().anchor('in1').label('Buzzer', 'right'); d += bz
    l = elm.Line().at(bz.absanchors['in2']).down().length(0.6); d += l
    d += elm.Ground().at(l.end).right()

    d += elm.Label().at((-6, -11.5)).label(
        'ULTRASONIC DISTANCE ALARM  ·  emirhan-aktas  ·  Rev 1.1\n'
        'Same-named blue labels are connected. All +5V and GND are common (Arduino 5V / GND).',
        loc='right', fontsize=10, halign='left')

    d.save('wiring.png', dpi=200)
    d.save('wiring.svg')
print('ok')
