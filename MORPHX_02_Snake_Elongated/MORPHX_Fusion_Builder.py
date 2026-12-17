"""Shared Autodesk Fusion builder for the four MORPH-X static mode concepts."""
import adsk.core
import adsk.fusion
import os
import math
import traceback

MM = 0.1  # Fusion API length units are cm.
OUT_DIR = os.path.dirname(os.path.abspath(__file__))

def pt(x, y, z=0):
    return adsk.core.Point3D.create(x*MM, y*MM, z*MM)

def new_component(root, name):
    occ = root.occurrences.addNewComponent(adsk.core.Matrix3D.create())
    occ.component.name = name
    return occ.component

def xy_plane(comp, z):
    inp = comp.constructionPlanes.createInput()
    inp.setByOffset(comp.xYConstructionPlane, adsk.core.ValueInput.createByReal(z*MM))
    return comp.constructionPlanes.add(inp)

def add_box(comp, name, x, y, z, dx, dy, dz):
    sk = comp.sketches.add(xy_plane(comp, z))
    sk.sketchCurves.sketchLines.addTwoPointRectangle(pt(x, y), pt(x+dx, y+dy))
    profile = sk.profiles.item(0)
    inp = comp.features.extrudeFeatures.createInput(
        profile, adsk.fusion.FeatureOperations.NewBodyFeatureOperation)
    inp.setDistanceExtent(False, adsk.core.ValueInput.createByReal(dz*MM))
    body = comp.features.extrudeFeatures.add(inp).bodies.item(0)
    body.name = name
    return body

def add_wheel(comp, name, x, y_center, z_center, radius=27, width=14):
    plane_in = comp.constructionPlanes.createInput()
    plane_in.setByOffset(comp.yZConstructionPlane, adsk.core.ValueInput.createByReal(x*MM))
    plane = comp.constructionPlanes.add(plane_in)
    sk = comp.sketches.add(plane)
    sk.sketchCurves.sketchCircles.addByCenterRadius(pt(y_center, z_center), radius*MM)
    inp = comp.features.extrudeFeatures.createInput(
        sk.profiles.item(0), adsk.fusion.FeatureOperations.NewBodyFeatureOperation)
    inp.setDistanceExtent(False, adsk.core.ValueInput.createByReal(width*MM))
    body = comp.features.extrudeFeatures.add(inp).bodies.item(0)
    body.name = name
    return body

def shell(root, width, length, label, x0=0, y0=0, z0=8, wall_h=27):
    c = new_component(root, label)
    t = 3
    add_box(c, label+' floor', x0, y0, z0, width, length, t)
    add_box(c, label+' left wall', x0, y0+t, z0+t, t, length-2*t, wall_h)
    add_box(c, label+' right wall', x0+width-t, y0+t, z0+t, t, length-2*t, wall_h)
    add_box(c, label+' front wall', x0+t, y0, z0+t, width-2*t, t, wall_h)
    add_box(c, label+' rear wall', x0+t, y0+length-t, z0+t, width-2*t, t, wall_h)
    return c

def add_electronics(root, x, y, z):
    battery = new_component(root, 'Battery placeholder')
    add_box(battery, 'Battery pack (approx.)', x, y, z, 55, 36, 18)
    mcu = new_component(root, 'Microcontroller placeholder')
    add_box(mcu, 'Microcontroller board (approx.)', x+58, y+2, z, 30, 28, 5)
    driver = new_component(root, 'Motor driver placeholder')
    add_box(driver, 'Motor driver board (approx.)', x+58, y+34, z, 30, 28, 5)

def add_motors_and_wheels(root, width, wheel_y, wheel_z=28, left_x=-14, right_x=None):
    if right_x is None:
        right_x = width
    # Two wheels are on the left/right sides; motor cases are placeholders.
    wheels = new_component(root, 'Two drive wheels')
    add_wheel(wheels, 'Left drive wheel', left_x, wheel_y, wheel_z)
    add_wheel(wheels, 'Right drive wheel', right_x, wheel_y, wheel_z)
    motors = new_component(root, 'Two geared DC motor placeholders')
    add_box(motors, 'Left geared motor', 4, wheel_y-20, 18, 30, 40, 20)
    add_box(motors, 'Right geared motor', width-34, wheel_y-20, 18, 30, 40, 20)

def add_servo(root, x, y, z):
    c = new_component(root, 'Morphing servo placeholder')
    add_box(c, 'Servo body (approx.)', x, y, z, 23, 13, 28)
    add_box(c, 'Servo horn (schematic)', x-3, y-7, z+25, 29, 7, 3)

def build_mode(mode):
    app = adsk.core.Application.get()
    ui = app.userInterface
    doc = app.documents.add(adsk.core.DocumentTypes.FusionDesignDocumentType)
    design = adsk.fusion.Design.cast(doc.products.itemByProductType('DesignProductType'))
    root = design.rootComponent

    W = 100
    if mode == 'COMPACT':
        L = 125
        shell(root, W, L, 'Compact chassis')
        add_motors_and_wheels(root, W, 62)
        add_servo(root, 38, 53, 19)
        add_electronics(root, 8, 14, 12)
        add_box(new_component(root, 'Folded morphology panels'), 'Left folded panel', 5, 10, 48, 90, 8, 3)
        add_box(new_component(root, 'Folded panel right'), 'Right folded panel', 5, 107, 48, 90, 8, 3)
        description = 'Compact folded footprint'

    elif mode == 'SNAKE':
        L = 235
        core_y = 68
        shell(root, W, 99, 'Snake mode electronics core', y0=core_y)
        add_motors_and_wheels(root, W, core_y+49)
        add_servo(root, 38, core_y+40, 19)
        add_electronics(root, 8, core_y+8, 12)
        links = new_component(root, 'Elongated passive body links')
        add_box(links, 'Front extension link', 10, 5, 20, 80, 63, 16)
        add_box(links, 'Rear extension link', 10, 167, 20, 80, 63, 16)
        joints = new_component(root, 'Passive link hinge blocks')
        for y in (62, 162):
            add_box(joints, 'Link hinge block', 35, y, 16, 30, 12, 22)
        description = 'Snake / elongated static configuration'

    elif mode == 'WIDE':
        L = 110
        shell(root, W, L, 'Wide mode central chassis')
        add_motors_and_wheels(root, W, 55, left_x=-64, right_x=150)
        add_servo(root, 38, 45, 19)
        add_electronics(root, 8, 12, 12)
        arms = new_component(root, 'Wide stance outriggers')
        add_box(arms, 'Left stance beam', -50, 43, 12, 50, 24, 12)
        add_box(arms, 'Right stance beam', 100, 43, 12, 50, 24, 12)
        add_box(arms, 'Left upper morphology plate', -48, 28, 29, 48, 54, 5)
        add_box(arms, 'Right upper morphology plate', 100, 28, 29, 48, 54, 5)
        description = 'Wide / stable static configuration'

    elif mode == 'MANIPULATION':
        L = 120
        shell(root, W, L, 'Manipulation mode drive base')
        add_motors_and_wheels(root, W, 60)
        add_servo(root, 38, 50, 19)
        add_electronics(root, 8, 10, 12)
        mast = new_component(root, 'Raised manipulation posture')
        add_box(mast, 'Rear upright support', 15, 70, 38, 18, 24, 78)
        add_box(mast, 'Front upright support', 67, 70, 38, 18, 24, 78)
        add_box(mast, 'Raised payload platform', 15, 58, 116, 70, 48, 8)
        add_box(mast, 'Future arm mounting plate', 32, 102, 124, 36, 8, 28)
        description = 'Raised manipulation static configuration'
    else:
        raise ValueError('Unknown MORPH-X mode: ' + mode)

    # Export each mode as editable Fusion archive and neutral STEP assembly.
    stem = 'MORPHX_' + mode.title()
    exp = design.exportManager
    archive = os.path.join(OUT_DIR, stem + '.f3d')
    step = os.path.join(OUT_DIR, stem + '.step')
    archive_opts = exp.createFusionArchiveExportOptions(archive, root)
    step_opts = exp.createSTEPExportOptions(step, root)
    if not archive_opts or not step_opts:
        raise RuntimeError('Fusion could not create export options for ' + mode)
    exp.execute(archive_opts)
    exp.execute(step_opts)
    ui.messageBox('Created ' + description + '\nF3D and STEP exported to:\n' + OUT_DIR)

def run_mode(mode):
    try:
        build_mode(mode)
    except:
        adsk.core.Application.get().userInterface.messageBox(
            'MORPH-X ' + mode + ' build failed:\n' + traceback.format_exc())
