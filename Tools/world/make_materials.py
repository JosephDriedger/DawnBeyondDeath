"""
Author the world materials (run headless in UE):

    UnrealEditor-Cmd.exe <project> -run=pythonscript -script=Tools/world/make_materials.py -unattended -nosplash -nullrhi

Creates /Game/World/Materials:
    M_DBD_Terrain   ground: ash / rock / paving / ember cracks from vertex colours (R rock, G road, B ember)
    M_DBD_Structure masonry, wood, statues: world-space grain; vertex colours R tint, G glow, B soot/moss
    M_DBD_Emissive  emissive lamps, ember, fungus, glass
    M_DBD_Sky       sky dome: gradient, horizon glow, stars
    M_DBD_Particle  additive motes
and one material instance per region slot (MI_<Region>_<Slot>).
"""
import unreal

PATH = "/Game/World/Materials"
tools = unreal.AssetToolsHelpers.get_asset_tools()
mel = unreal.MaterialEditingLibrary
eal = unreal.EditorAssetLibrary
LOG = []


def log(m):
    LOG.append(m)
    unreal.log("[mat] " + m)


def new_material(name):
    full = PATH + "/" + name
    if eal.does_asset_exist(full):
        eal.delete_asset(full)
    return tools.create_asset(name, PATH, unreal.Material, unreal.MaterialFactoryNew())


def node(mat, cls, x, y):
    return mel.create_material_expression(mat, cls, x, y)


def vec_param(mat, name, value, x, y):
    n = node(mat, unreal.MaterialExpressionVectorParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", unreal.LinearColor(*value))
    return n


def scalar_param(mat, name, value, x, y):
    n = node(mat, unreal.MaterialExpressionScalarParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("default_value", value)
    return n


def const(mat, v, x, y):
    n = node(mat, unreal.MaterialExpressionConstant, x, y)
    n.set_editor_property("r", v)
    return n


def noise(mat, wp, scale, x, y, levels=4, turb=False, lo=0.0, hi=1.0):
    mul = node(mat, unreal.MaterialExpressionMultiply, x - 220, y)
    mel.connect_material_expressions(wp, "", mul, "A")
    c = const(mat, scale, x - 400, y + 40)
    mel.connect_material_expressions(c, "", mul, "B")
    n = node(mat, unreal.MaterialExpressionNoise, x, y)
    n.set_editor_property("scale", 1.0)
    n.set_editor_property("levels", levels)
    n.set_editor_property("output_min", lo)
    n.set_editor_property("output_max", hi)
    n.set_editor_property("level_scale", 2.0)
    n.set_editor_property("turbulence", turb)
    n.set_editor_property("noise_function", unreal.NoiseFunction.NOISEFUNCTION_GRADIENT_ALU)
    mel.connect_material_expressions(mul, "", n, "Position")
    return n


def custom(mat, code, inputs, out_type, x, y, desc="Custom"):
    n = node(mat, unreal.MaterialExpressionCustom, x, y)
    n.set_editor_property("code", code)
    n.set_editor_property("description", desc)
    n.set_editor_property("output_type", out_type)
    ins = []
    for nm in inputs:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", nm)
        ins.append(ci)
    n.set_editor_property("inputs", ins)
    return n


F3 = unreal.CustomMaterialOutputType.CMOT_FLOAT3
F1 = unreal.CustomMaterialOutputType.CMOT_FLOAT1


TEX = "/Game/World/Textures"


def tex_param(mat, name, tex_name, sampler, x, y):
    """A texture object parameter (for custom HLSL), defaulting to one of the generated surface textures."""
    n = node(mat, unreal.MaterialExpressionTextureObjectParameter, x, y)
    n.set_editor_property("parameter_name", name)
    n.set_editor_property("texture", unreal.load_asset("%s/%s" % (TEX, tex_name)))
    n.set_editor_property("sampler_type", sampler)
    return n


COLOR = unreal.MaterialSamplerType.SAMPLERTYPE_COLOR
NORMAL = unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL
MASKS = unreal.MaterialSamplerType.SAMPLERTYPE_MASKS

# Triplanar in world space, no UVs needed: walls get (along the wall, down), floors (x, y), so courses stay level and bark
# runs up a trunk. The normal maps store r = -dh/du, g = +dh/dv; the surface bends by r*T - g*B where T, B are the world
# directions of u and v on each projection - which holds on either side of a wall, so no tangents are needed.
TRI_COMMON = """
float3 n = normalize(N);
float3 w = pow(abs(n), 6.0); w /= (w.x + w.y + w.z);
float2 ux = float2(WP.y, -WP.z) / S;
float2 uy = float2(WP.x, -WP.z) / S;
float2 uz = WP.xy / S;
"""
TRI_SAMPLE3 = """
float3 tx = Texture2DSample(T, TSampler, ux).rgb;
float3 ty = Texture2DSample(T, TSampler, uy).rgb;
float3 tz = Texture2DSample(T, TSampler, uz).rgb;
return tx * w.x + ty * w.y + tz * w.z;
"""
TRI_NORMAL = """
float2 sx = Texture2DSample(T, TSampler, ux).rg * 2.0 - 1.0;
float2 sy = Texture2DSample(T, TSampler, uy).rg * 2.0 - 1.0;
float2 sz = Texture2DSample(T, TSampler, uz).rg * 2.0 - 1.0;
float3 px = sx.x * float3(0, 1, 0) - sx.y * float3(0, 0, -1);
float3 py = sy.x * float3(1, 0, 0) - sy.y * float3(0, 0, -1);
float3 pz = sz.x * float3(1, 0, 0) - sz.y * float3(0, 1, 0);
return normalize(n + (px * w.x + py * w.y + pz * w.z) * K);
"""


def triplanar(mat, kind, wp, nrm, texnode, scale, k, x, y, desc):
    code = TRI_COMMON + (TRI_NORMAL if kind == "normal" else TRI_SAMPLE3)
    ins = ["WP", "N", "T", "S"] + (["K"] if kind == "normal" else [])
    c = custom(mat, code, ins, F3, x, y, desc)
    wire(wp, "", c, "WP")
    wire(nrm, "", c, "N")
    wire(texnode, "", c, "T")
    wire(scale, "", c, "S")
    if kind == "normal":
        wire(k, "", c, "K")
    return c


def wire(src, out, dst, name):
    mel.connect_material_expressions(src, out, dst, name)


# ─────────────────────────────────────────────────────────────────────────────
def build_terrain():
    m = new_material("M_DBD_Terrain")
    m.set_editor_property("tangent_space_normal", False)
    wp = node(m, unreal.MaterialExpressionWorldPosition, -1400, 0)
    vc = node(m, unreal.MaterialExpressionVertexColor, -1400, 200)
    vn = node(m, unreal.MaterialExpressionVertexNormalWS, -1400, 350)
    tm = node(m, unreal.MaterialExpressionTime, -1400, 500)
    n_big = noise(m, wp, 0.0006, -900, -300, 3)
    n_mid = noise(m, wp, 0.006, -900, -150, 4)
    n_fine = noise(m, wp, 0.05, -900, 0, 3)
    ash = vec_param(m, "AshColor", (0.05, 0.05, 0.055), -900, 300)
    ash2 = vec_param(m, "AshColor2", (0.12, 0.115, 0.125), -900, 380)
    rock = vec_param(m, "RockColor", (0.075, 0.068, 0.072), -900, 460)
    road = vec_param(m, "RoadColor", (0.10, 0.095, 0.10), -900, 540)
    ember = vec_param(m, "EmberColor", (1.0, 0.24, 0.05), -900, 620)
    ember_s = scalar_param(m, "EmberStrength", 6.0, -900, 700)
    ad = tex_param(m, "GroundColor", "T_DBD_Ash_D", COLOR, -1800, 700)
    an = tex_param(m, "GroundNormal", "T_DBD_Ash_N", NORMAL, -1800, 820)
    am = tex_param(m, "GroundMasks", "T_DBD_Ash_M", MASKS, -1800, 940)
    fd = tex_param(m, "PavingColor", "T_DBD_Flagstone_D", COLOR, -1800, 1060)
    fn = tex_param(m, "PavingNormal", "T_DBD_Flagstone_N", NORMAL, -1800, 1180)
    fm = tex_param(m, "PavingMasks", "T_DBD_Flagstone_M", MASKS, -1800, 1300)
    rd = tex_param(m, "RockColorMap", "T_DBD_Rock_D", COLOR, -1800, 1420)
    rn = tex_param(m, "RockNormal", "T_DBD_Rock_N", NORMAL, -1800, 1540)
    gs = scalar_param(m, "GroundScale", 400.0, -1800, 1660)
    ps = scalar_param(m, "PavingScale", 600.0, -1800, 1720)
    rs = scalar_param(m, "RockScale", 500.0, -1800, 1780)
    kk = scalar_param(m, "Bump", 1.0, -1800, 1840)

    rock_c = triplanar(m, "colour", wp, vn, rd, rs, None, -1000, 1400, "RockColour")
    rock_n = triplanar(m, "normal", wp, vn, rn, rs, kk, -1000, 1550, "RockNormal")

    # ground and paving lie flat: one projection from above, the ground mixed with a larger copy of itself to hide the repeat
    surf = custom(m, """
float2 g = WP.xy / GS;
float3 a1 = Texture2DSample(AD, ADSampler, g).rgb;
float3 a2 = Texture2DSample(AD, ADSampler, g * 0.27 + 0.37).rgb;
float  ag = lerp(a1.r, a2.r, 0.45) * 2.0;
float2 p = WP.xy / PS;
float  pg = Texture2DSample(FD, FDSampler, p).r * 2.0;
float  pm = Texture2DSample(FM, FMSampler, p).r;
float3 ashc = lerp(Ash, Ash2, saturate(NB*1.6 - 0.25)) * ag * (0.85 + 0.3*NF);
float3 rockc = Rock * (0.65 + 0.8*NM) * RockC * 2.0;
float3 roadc = Road * pg * (0.85 + 0.3*NF) * lerp(1.0, pm, 0.5);
float3 c = lerp(ashc, rockc, saturate(VC.r));
c = lerp(c, roadc, saturate(VC.g));
c = lerp(c, c*0.35, saturate(VC.b)*0.8);      // ember cracks scorch the ground around them
return c;
""", ["WP", "VC", "NB", "NM", "NF", "Ash", "Ash2", "Rock", "Road", "AD", "FD", "FM", "GS", "PS", "RockC"], F3, -300, 0, "TerrainColour")
    for src, nm in ((wp, "WP"), (vc, "VC"), (n_big, "NB"), (n_mid, "NM"), (n_fine, "NF"), (ash, "Ash"), (ash2, "Ash2"), (rock, "Rock"), (road, "Road"),
                    (ad, "AD"), (fd, "FD"), (fm, "FM"), (gs, "GS"), (ps, "PS"), (rock_c, "RockC")):
        wire(src, "", surf, nm)
    mel.connect_material_property(surf, "", unreal.MaterialProperty.MP_BASE_COLOR)

    nrm = custom(m, """
float3 n = normalize(N);
float2 g = WP.xy / GS;
float2 sa = Texture2DSample(AN, ANSampler, g).rg * 2.0 - 1.0;
float2 sp = Texture2DSample(PN, PNSampler, WP.xy / PS).rg * 2.0 - 1.0;
float2 s2 = lerp(sa, sp, saturate(VC.g));
float3 flat = normalize(n + (s2.x * float3(1, 0, 0) - s2.y * float3(0, 1, 0)) * K);
return normalize(lerp(flat, RockN, saturate(VC.r)));
""", ["WP", "N", "VC", "AN", "PN", "GS", "PS", "K", "RockN"], F3, -300, 500, "GroundNormal")
    for src, nm in ((wp, "WP"), (vn, "N"), (vc, "VC"), (an, "AN"), (fn, "PN"), (gs, "GS"), (ps, "PS"), (kk, "K"), (rock_n, "RockN")):
        wire(src, "", nrm, nm)
    mel.connect_material_property(nrm, "", unreal.MaterialProperty.MP_NORMAL)

    emis = custom(m, """
float pulse = 0.65 + 0.35*sin(T*0.9 + NM*9.0);
float g = saturate(VC.b) * pulse * (0.4 + 0.9*NM);
return EmberC * Strength * g;
""", ["VC", "NM", "T", "EmberC", "Strength"], F3, -300, 300, "EmberGlow")
    for src, nm in ((vc, "VC"), (n_mid, "NM"), (tm, "T"), (ember, "EmberC"), (ember_s, "Strength")):
        wire(src, "", emis, nm)
    mel.connect_material_property(emis, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    rough = custom(m, """
float ra = Texture2DSample(AM, AMSampler, WP.xy / GS).g;
float rp = Texture2DSample(FM, FMSampler, WP.xy / PS).g;
return lerp(ra, rp, saturate(VC.g));
""", ["WP", "VC", "AM", "FM", "GS", "PS"], F1, -300, 700, "GroundRough")
    for src, nm in ((wp, "WP"), (vc, "VC"), (am, "AM"), (fm, "FM"), (gs, "GS"), (ps, "PS")):
        wire(src, "", rough, nm)
    mel.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Terrain")
    return m


def build_structure():
    m = new_material("M_DBD_Structure")
    m.set_editor_property("tangent_space_normal", False)       # the normal is worked out in world space (triplanar)
    wp = node(m, unreal.MaterialExpressionWorldPosition, -1400, 0)
    vc = node(m, unreal.MaterialExpressionVertexColor, -1400, 200)
    vn = node(m, unreal.MaterialExpressionVertexNormalWS, -1400, 300)
    tm = node(m, unreal.MaterialExpressionTime, -1400, 500)
    n_mid = noise(m, wp, 0.004, -900, -300, 4)
    n_fine = noise(m, wp, 0.03, -900, -150, 3)
    c1 = vec_param(m, "BaseColor", (0.10, 0.10, 0.11), -900, 200)
    c2 = vec_param(m, "BaseColor2", (0.20, 0.20, 0.22), -900, 280)
    soot = vec_param(m, "SootColor", (0.015, 0.015, 0.017), -900, 360)
    ember = vec_param(m, "EmberColor", (1.0, 0.24, 0.05), -900, 440)
    ember_s = scalar_param(m, "EmberStrength", 8.0, -900, 520)
    rough_p = scalar_param(m, "Roughness", 0.85, -900, 600)
    metal_p = scalar_param(m, "Metallic", 0.0, -900, 680)
    td = tex_param(m, "PatternColor", "T_DBD_Masonry_D", COLOR, -1700, 700)
    tn = tex_param(m, "PatternNormal", "T_DBD_Masonry_N", NORMAL, -1700, 900)
    tmk = tex_param(m, "PatternMasks", "T_DBD_Masonry_M", MASKS, -1700, 1100)
    sc = scalar_param(m, "PatternScale", 300.0, -1700, 1300)
    bump = scalar_param(m, "PatternBump", 1.0, -1700, 1380)

    tex_c = triplanar(m, "colour", wp, vn, td, sc, None, -700, 700, "PatternColour")
    tex_m = triplanar(m, "masks", wp, vn, tmk, sc, None, -700, 1100, "PatternMasks")
    tex_n = triplanar(m, "normal", wp, vn, tn, sc, bump, -700, 900, "PatternNormal")

    base = custom(m, """
float3 c = lerp(C1, C2, saturate(VC.r*0.9 + (NM-0.5)*0.6));
c *= (0.80 + 0.40*NF) * TexC * 2.0;                      // the surface itself: stone, render, bark
c *= lerp(1.0, Mk.r, 0.6);                               // grime settles in joints and cracks
c = lerp(c, Soot, saturate(VC.b)*0.75);                  // soot / moss / wetness
return c;
""", ["VC", "NM", "NF", "C1", "C2", "Soot", "TexC", "Mk"], F3, -300, 0, "StructureColour")
    for src, nm in ((vc, "VC"), (n_mid, "NM"), (n_fine, "NF"), (c1, "C1"), (c2, "C2"), (soot, "Soot"), (tex_c, "TexC"), (tex_m, "Mk")):
        wire(src, "", base, nm)
    mel.connect_material_property(base, "", unreal.MaterialProperty.MP_BASE_COLOR)
    mel.connect_material_property(tex_n, "", unreal.MaterialProperty.MP_NORMAL)

    emis = custom(m, """
float3 p = WP;
float f = sin(p.x*0.0110 + 2.0*sin(p.y*0.0070 + p.z*0.0050))
        + sin(p.y*0.0130 + 2.0*sin(p.z*0.0090 + p.x*0.0060))
        + sin(p.z*0.0100 + 2.0*sin(p.x*0.0080 + p.y*0.0060));
float crack = saturate(1.0 - abs(f) * 14.0);                          // thin curving seams where the smooth field crosses zero
float pulse = 0.7 + 0.3*sin(T*0.8 + f*3.0);
return EmberC * Strength * saturate(VC.g) * pulse * crack;
""", ["WP", "VC", "T", "EmberC", "Strength"], F3, -300, 300, "StructureGlow")
    for src, nm in ((wp, "WP"), (vc, "VC"), (tm, "T"), (ember, "EmberC"), (ember_s, "Strength")):
        wire(src, "", emis, nm)
    mel.connect_material_property(emis, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    rough = custom(m, "return saturate(lerp(R, Mk.g, 0.7));", ["R", "Mk"], F1, -300, 500, "StructureRough")
    wire(rough_p, "", rough, "R")
    wire(tex_m, "", rough, "Mk")
    mel.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    ao = custom(m, "return Mk.r;", ["Mk"], F1, -300, 560, "StructureAO")
    wire(tex_m, "", ao, "Mk")
    mel.connect_material_property(ao, "", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)
    mel.connect_material_property(metal_p, "", unreal.MaterialProperty.MP_METALLIC)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Structure")
    return m


def build_emissive():
    m = new_material("M_DBD_Emissive")
    vc = node(m, unreal.MaterialExpressionVertexColor, -900, 0)
    tm = node(m, unreal.MaterialExpressionTime, -900, 150)
    col = vec_param(m, "Color", (1.0, 0.3, 0.08), -900, 300)
    st = scalar_param(m, "Strength", 12.0, -900, 400)
    pulse = scalar_param(m, "Pulse", 0.25, -900, 480)
    e = custom(m, """
float p = 1.0 + Pulse*sin(T*1.7 + WPhase);
return C * S * p;
""", ["T", "C", "S", "Pulse", "WPhase"], F3, -300, 0, "Emit")
    ph = const(m, 0.0, -900, 560)
    for src, nm in ((tm, "T"), (col, "C"), (st, "S"), (pulse, "Pulse"), (ph, "WPhase")):
        wire(src, "", e, nm)
    mel.connect_material_property(e, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    black = const(m, 0.0, -300, 200)
    mel.connect_material_property(black, "", unreal.MaterialProperty.MP_BASE_COLOR)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Emissive")
    return m


def build_sky():
    m = new_material("M_DBD_Sky")
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("two_sided", True)
    wp = node(m, unreal.MaterialExpressionWorldPosition, -1400, 0)
    op = node(m, unreal.MaterialExpressionObjectPositionWS, -1400, 120)
    zen = vec_param(m, "ZenithColor", (0.002, 0.002, 0.006), -1000, 200)
    hor = vec_param(m, "HorizonColor", (0.02, 0.018, 0.025), -1000, 280)
    gnd = vec_param(m, "GroundColor", (0.004, 0.004, 0.006), -1000, 360)
    gc = vec_param(m, "GlowColor", (1.0, 0.3, 0.08), -1000, 440)
    gd = vec_param(m, "GlowDir", (0.0, 1.0, 0.05), -1000, 520)
    gp = scalar_param(m, "GlowPower", 60.0, -1000, 600)
    gs = scalar_param(m, "GlowStrength", 5.0, -1000, 680)
    tm = node(m, unreal.MaterialExpressionTime, -1400, 300)
    n_cloud = noise(m, wp, 0.00002, -900, -200, 4)
    sky = custom(m, """
float3 d = normalize(WP - OP);
float h = d.z;
float3 c = lerp(Ground, Horizon, smoothstep(-0.28, 0.0, h));
c = lerp(c, Zenith, smoothstep(0.0, 0.65, h));
float3 gdir = normalize(GDir);
float g = pow(saturate(dot(d, gdir)), GPow);
float g2 = pow(saturate(dot(d, gdir)), max(GPow*0.06, 2.0));
c += GCol * (g * GStr + g2 * GStr * 0.06);
float3 s = floor(d * 180.0);
float st = step(0.9985, frac(sin(dot(s, float3(12.9898, 78.233, 37.719))) * 43758.5453));
c += st * smoothstep(0.02, 0.35, h) * float3(0.8, 0.85, 1.0) * 0.7;
c *= 0.85 + 0.3 * Cloud * smoothstep(-0.05, 0.4, h);
return c;
""", ["WP", "OP", "Zenith", "Horizon", "Ground", "GCol", "GDir", "GPow", "GStr", "Cloud"], F3, -300, 0, "SkyColour")
    for src, nm in ((wp, "WP"), (op, "OP"), (zen, "Zenith"), (hor, "Horizon"), (gnd, "Ground"), (gc, "GCol"), (gd, "GDir"), (gp, "GPow"), (gs, "GStr"), (n_cloud, "Cloud")):
        wire(src, "", sky, nm)
    mel.connect_material_property(sky, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Sky")
    return m


def build_particle():
    m = new_material("M_DBD_Particle")
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property("used_with_instanced_static_meshes", True)
    m.set_editor_property("two_sided", True)
    col = vec_param(m, "Color", (0.8, 0.75, 0.7), -600, 0)
    k = const(m, 6.0, -600, 100)
    mul = node(m, unreal.MaterialExpressionMultiply, -300, 0)
    wire(col, "", mul, "A")
    wire(k, "", mul, "B")
    mel.connect_material_property(mul, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Particle")
    return m


def build_water():
    m = new_material("M_DBD_Water")
    wp = node(m, unreal.MaterialExpressionWorldPosition, -1200, 0)
    tm = node(m, unreal.MaterialExpressionTime, -1200, 150)
    col = vec_param(m, "WaterColor", (0.005, 0.012, 0.015), -900, 300)
    n1 = noise(m, wp, 0.004, -900, -200, 3)
    emis = custom(m, """
float r = 0.5 + 0.5*sin(T*0.5 + N*6.0);
return C * (2.0 + 6.0*r);
""", ["T", "N", "C"], F3, -300, 200, "WaterGlint")
    wire(tm, "", emis, "T")
    wire(n1, "", emis, "N")
    wire(col, "", emis, "C")
    mel.connect_material_property(col, "", unreal.MaterialProperty.MP_BASE_COLOR)
    mel.connect_material_property(emis, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    r = const(m, 0.04, -300, 400)
    mel.connect_material_property(r, "", unreal.MaterialProperty.MP_ROUGHNESS)
    sp = const(m, 0.9, -300, 480)
    mel.connect_material_property(sp, "", unreal.MaterialProperty.MP_SPECULAR)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Water")
    return m


def build_beam():
    m = new_material("M_DBD_Beam")
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property("two_sided", True)
    # Also Soren's health glow, an overlay on his skeletal mesh (ASorenCharacter::UpdateGlow).
    m.set_editor_property("used_with_skeletal_mesh", True)
    wp = node(m, unreal.MaterialExpressionWorldPosition, -1200, 0)
    tm = node(m, unreal.MaterialExpressionTime, -1200, 150)
    col = vec_param(m, "Color", (0.75, 0.85, 1.0), -900, 300)
    st = scalar_param(m, "Strength", 2.0, -900, 380)
    n1 = noise(m, wp, 0.0009, -900, -200, 3)
    e = custom(m, """
float v = 0.55 + 0.45*sin(T*0.25 + N*7.0);
return C * S * v;
""", ["T", "N", "C", "S"], F3, -300, 100, "BeamGlow")
    for src, nm in ((tm, "T"), (n1, "N"), (col, "C"), (st, "S")):
        wire(src, "", e, nm)
    mel.connect_material_property(e, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Beam")
    return m


def build_cracks():
    """Soren's health (FINALE.md section 3): gold light breaking through the dark as cracks that widen as he weakens.
    An additive overlay on his skeletal mesh. The cracks are the cell borders of a Voronoi pattern in UV space, so
    they form a connected network and stay put on his armour while he moves. Strength 0..1 widens and brightens them."""
    m = new_material("M_DBD_Cracks")
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property("two_sided", True)
    m.set_editor_property("used_with_skeletal_mesh", True)
    uv = node(m, unreal.MaterialExpressionTextureCoordinate, -1200, 0)
    tm = node(m, unreal.MaterialExpressionTime, -1200, 150)
    col = vec_param(m, "Color", (1.0, 0.82, 0.48), -900, 300)
    st = scalar_param(m, "Strength", 0.3, -900, 380)
    e = custom(m, """
float s = saturate(S);
float2 base = UV.xy;
float crack = 0.0;
for (int layer = 0; layer < 2; layer++)
{
    float2 p = base * (layer == 0 ? 9.0 : 21.0);
    float2 ip = floor(p);
    float2 fp = p - ip;
    float d1 = 8.0;
    float d2 = 8.0;
    for (int j = -1; j <= 1; j++)
    {
        for (int i = -1; i <= 1; i++)
        {
            float2 g = float2(i, j);
            float2 cell = ip + g;
            float2 o = frac(sin(float2(dot(cell, float2(127.1, 311.7)), dot(cell, float2(269.5, 183.3)))) * 43758.5453);
            float2 r = g + o - fp;
            float d = dot(r, r);
            if (d < d1) { d2 = d1; d1 = d; }
            else if (d < d2) { d2 = d; }
        }
    }
    float edge = sqrt(d2) - sqrt(d1);
    float w = (layer == 0 ? 0.035 : 0.05) * (0.25 + 1.6 * s);
    float c = 1.0 - smoothstep(0.0, w, edge);
    crack = max(crack, layer == 0 ? c : c * step(0.3, s) * 0.8);
}
float flicker = 0.85 + 0.15 * sin(T * 2.2 + base.x * 30.0);
return C * crack * (0.4 + 3.2 * s) * flicker;
""", ["UV", "S", "C", "T"], F3, -300, 100, "CrackGlow")
    wire(uv, "", e, "UV")
    wire(st, "", e, "S")
    wire(col, "", e, "C")
    wire(tm, "", e, "T")
    mel.connect_material_property(e, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Cracks")
    return m


def build_smoke():
    """Smoke rising from the burning city (WASTELAND.md). Translucent and unlit; soft where the surface turns away from the
    camera, so stacked blobs read as a column, not as solids. Vertex colour B = density (the builder fades it up the
    column), G = ember underglow at the foot. Noise drifts upward with time."""
    m = new_material("M_DBD_Smoke")
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    m.set_editor_property("two_sided", True)
    wp = node(m, unreal.MaterialExpressionWorldPosition, -1400, 0)
    tm = node(m, unreal.MaterialExpressionTime, -1400, 150)
    vc = node(m, unreal.MaterialExpressionVertexColor, -1100, 300)
    nrm = node(m, unreal.MaterialExpressionVertexNormalWS, -1100, 420)
    cam = node(m, unreal.MaterialExpressionCameraVectorWS, -1100, 500)
    col = vec_param(m, "Color", (0.035, 0.032, 0.036), -1100, 600)
    ember = vec_param(m, "Ember", (1.0, 0.36, 0.08), -1100, 680)
    dens = scalar_param(m, "Density", 0.7, -1100, 760)
    drift = custom(m, "return WP - float3(T * 30.0, T * 12.0, T * 140.0);", ["WP", "T"], F3, -1150, -150, "SmokeDrift")
    wire(wp, "", drift, "WP")
    wire(tm, "", drift, "T")
    n1 = noise(m, drift, 0.0016, -800, -150, 4, True)
    op = custom(m, """
float facing = saturate(abs(dot(normalize(Nrm), normalize(Cam))));
float soft = facing * facing;
return saturate(soft * VC.b * (0.35 + 0.9 * N) * D);
""", ["Nrm", "Cam", "VC", "N", "D"], F1, -450, 0, "SmokeOpacity")
    for src, nm in ((nrm, "Nrm"), (cam, "Cam"), (vc, "VC"), (n1, "N"), (dens, "D")):
        wire(src, "", op, nm)
    em = custom(m, "return lerp(C * (0.6 + 0.6 * N), E * 2.5, VC.g * VC.g);", ["C", "E", "VC", "N"], F3, -450, 250, "SmokeColour")
    for src, nm in ((col, "C"), (ember, "E"), (vc, "VC"), (n1, "N")):
        wire(src, "", em, nm)
    mel.connect_material_property(op, "", unreal.MaterialProperty.MP_OPACITY)
    mel.connect_material_property(em, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Smoke")
    return m


def build_pulse_sprite():
    """Pulse's burst (NS_PulseBurst) drew every particle as a flat square: the sprite material had no shape. Rebuilt in
    place (the Niagara system keeps its reference): a soft round glow, hot at the centre, in the particle's colour and
    fading with its alpha."""
    path = "/Game/VFX/Abilities/M_PulseSprite"
    m = unreal.load_asset(path)
    mel.delete_all_material_expressions(m)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("two_sided", True)
    m.set_editor_property("used_with_niagara_sprites", True)
    uv = node(m, unreal.MaterialExpressionTextureCoordinate, -900, 0)
    pc = node(m, unreal.MaterialExpressionParticleColor, -900, 200)
    st = scalar_param(m, "Intensity", 6.0, -900, 400)
    e = custom(m, """
float r = length(UV - 0.5) * 2.0;
float soft = saturate(1.0 - r);
float glow = soft * soft * 0.7 + pow(soft, 8.0) * 1.6;      // a soft halo and a hot core
return PC * PA * glow * S;
""", ["UV", "PC", "PA", "S"], F3, -400, 100, "PulseSpriteGlow")
    wire(uv, "", e, "UV")
    wire(pc, "", e, "PC")
    wire(pc, "A", e, "PA")                                  # the colour pin is RGB only; alpha has its own
    wire(st, "", e, "S")
    mel.connect_material_property(e, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(m)
    eal.save_asset(path, only_if_is_dirty=False)
    return m


def build_restore():
    """Restoration (concept art 04): the armour turns to gold from the feet up, with a bright seam at the front.
    An overlay for skeletal meshes, driven by one scalar (ADBDCharacterBase::BeginRestoration)."""
    m = new_material("M_DBD_Restore")
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_DEFAULT_LIT)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    m.set_editor_property("two_sided", True)
    m.set_editor_property("used_with_skeletal_mesh", True)
    wp = node(m, unreal.MaterialExpressionWorldPosition, -1400, 0)
    op = node(m, unreal.MaterialExpressionObjectPositionWS, -1400, 120)
    tm = node(m, unreal.MaterialExpressionTime, -1400, 240)
    r = scalar_param(m, "Restoration", 0.0, -1100, 320)
    h = scalar_param(m, "Height", 230.0, -1100, 400)
    mo = scalar_param(m, "MaxOpacity", 1.0, -1100, 440)
    col = vec_param(m, "Color", (1.0, 0.74, 0.32), -1100, 480)
    n1 = noise(m, wp, 0.02, -1100, -200, 3)
    common = """
float h = WP.z - OP.z;
float seamY = R * (H + 40.0) - 20.0;
float edge = (N - 0.5) * 24.0;
"""
    opacity = custom(m, common + """
if (R <= 0.001) return 0.0;
return saturate((seamY + edge - h) / 20.0) * 0.58;
""", ["WP", "OP", "R", "H", "N"], F1, -700, 0, "RestoreOpacity")
    emis = custom(m, common + """
if (R <= 0.001) return float3(0, 0, 0);
float seam = exp(-abs(h - seamY - edge) / 10.0);
float shimmer = 0.85 + 0.15 * sin(T * 3.0 + N * 9.0);
return C * (0.10 + 3.0 * seam) * shimmer;
""", ["WP", "OP", "R", "H", "N", "C", "T"], F3, -700, 200, "RestoreEmissive")
    for dst in (opacity, emis):
        wire(wp, "", dst, "WP")
        wire(op, "", dst, "OP")
        wire(r, "", dst, "R")
        wire(h, "", dst, "H")
        wire(n1, "", dst, "N")
    wire(col, "", emis, "C")
    wire(tm, "", emis, "T")
    # MaxOpacity scales the 0.58 above (1.0 = as authored); the young-Soren memories turn it down to keep the ghost visible.
    scaled = node(m, unreal.MaterialExpressionMultiply, -450, 0)
    mel.connect_material_expressions(opacity, "", scaled, "A")
    mel.connect_material_expressions(mo, "", scaled, "B")
    mel.connect_material_property(scaled, "", unreal.MaterialProperty.MP_OPACITY)
    mel.connect_material_property(emis, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    base = node(m, unreal.MaterialExpressionConstant3Vector, -700, 400)
    base.set_editor_property("constant", unreal.LinearColor(1.0, 0.68, 0.24, 1.0))
    mel.connect_material_property(base, "", unreal.MaterialProperty.MP_BASE_COLOR)
    me = const(m, 0.55, -700, 520)
    mel.connect_material_property(me, "", unreal.MaterialProperty.MP_METALLIC)
    ro = const(m, 0.38, -700, 580)
    mel.connect_material_property(ro, "", unreal.MaterialProperty.MP_ROUGHNESS)
    mel.recompile_material(m)
    eal.save_asset(PATH + "/M_DBD_Restore")
    return m


# ─────────────────────────────────────────────────────────────────────────────
def instance(name, parent_name, vectors=None, scalars=None, textures=None):
    full = PATH + "/" + name
    if eal.does_asset_exist(full):
        eal.delete_asset(full)
    mic = tools.create_asset(name, PATH, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    parent = unreal.load_asset(PATH + "/" + parent_name)
    mic.set_editor_property("parent", parent)
    for k, v in (vectors or {}).items():
        mel.set_material_instance_vector_parameter_value(mic, k, unreal.LinearColor(*v))
    for k, v in (scalars or {}).items():
        mel.set_material_instance_scalar_parameter_value(mic, k, v)
    for k, v in (textures or {}).items():
        mel.set_material_instance_texture_parameter_value(mic, k, unreal.load_asset("%s/%s" % (TEX, v)))
    eal.save_asset(full)
    return mic


PALETTES = {
    "Ash": dict(
        terrain=dict(v=dict(AshColor=(0.038, 0.038, 0.043), AshColor2=(0.105, 0.10, 0.11), RockColor=(0.06, 0.055, 0.06), RoadColor=(0.085, 0.082, 0.09), EmberColor=(1.0, 0.22, 0.04)), s=dict(EmberStrength=3.0)),
        stone=dict(v=dict(BaseColor=(0.085, 0.085, 0.095), BaseColor2=(0.20, 0.195, 0.21), SootColor=(0.012, 0.012, 0.014), EmberColor=(1.0, 0.24, 0.05)), s=dict(EmberStrength=14.0, Roughness=0.86)),
        dark=dict(v=dict(BaseColor=(0.045, 0.045, 0.052), BaseColor2=(0.11, 0.105, 0.115), SootColor=(0.008, 0.008, 0.01), EmberColor=(1.0, 0.2, 0.04)), s=dict(EmberStrength=16.0, Roughness=0.9)),
        wood=dict(v=dict(BaseColor=(0.30, 0.29, 0.27), BaseColor2=(0.50, 0.48, 0.44), SootColor=(0.05, 0.05, 0.05), EmberColor=(1.0, 0.3, 0.05)), s=dict(EmberStrength=0.0, Roughness=0.8)),
        glow=dict(v=dict(Color=(1.0, 0.36, 0.09)), s=dict(Strength=14.0, Pulse=0.3)),
        special=dict(v=dict(BaseColor=(0.13, 0.125, 0.13), BaseColor2=(0.30, 0.29, 0.30), SootColor=(0.02, 0.02, 0.022), EmberColor=(1.0, 0.2, 0.04)), s=dict(EmberStrength=0.0, Roughness=0.78)),
        water=dict(v=dict(WaterColor=(0.004, 0.005, 0.008)), s={}),
        beam=dict(v=dict(Color=(1.0, 0.5, 0.2)), s=dict(Strength=1.0)),
    ),
    "Veil": dict(
        terrain=dict(v=dict(AshColor=(0.010, 0.020, 0.018), AshColor2=(0.028, 0.050, 0.045), RockColor=(0.024, 0.020, 0.024), RoadColor=(0.05, 0.05, 0.056), EmberColor=(0.3, 1.0, 0.7)), s=dict(EmberStrength=1.7)),   # Veilwood runs +0.9 EV brighter: glow toned down to match
        stone=dict(v=dict(BaseColor=(0.05, 0.055, 0.06), BaseColor2=(0.12, 0.13, 0.13), SootColor=(0.01, 0.02, 0.02), EmberColor=(0.3, 1.0, 0.7)), s=dict(EmberStrength=6.0, Roughness=0.88)),
        dark=dict(v=dict(BaseColor=(0.03, 0.035, 0.04), BaseColor2=(0.08, 0.09, 0.09), SootColor=(0.008, 0.016, 0.016), EmberColor=(0.3, 1.0, 0.7)), s=dict(EmberStrength=6.0, Roughness=0.9)),
        wood=dict(v=dict(BaseColor=(0.035, 0.032, 0.036), BaseColor2=(0.15, 0.13, 0.14), SootColor=(0.01, 0.02, 0.02), EmberColor=(0.35, 1.0, 0.7)), s=dict(EmberStrength=0.0, Roughness=0.86)),
        glow=dict(v=dict(Color=(0.35, 1.0, 0.75)), s=dict(Strength=5.0, Pulse=0.35)),
        special=dict(v=dict(BaseColor=(0.006, 0.014, 0.011), BaseColor2=(0.02, 0.04, 0.03), SootColor=(0.004, 0.01, 0.008), EmberColor=(0.3, 1.0, 0.7)), s=dict(EmberStrength=0.0, Roughness=0.95)),
        water=dict(v=dict(WaterColor=(0.004, 0.012, 0.014)), s={}),
        beam=dict(v=dict(Color=(0.45, 0.9, 0.85)), s=dict(Strength=1.2)),
    ),
    "Cath": dict(
        terrain=dict(v=dict(AshColor=(0.030, 0.034, 0.050), AshColor2=(0.070, 0.076, 0.10), RockColor=(0.05, 0.055, 0.07), RoadColor=(0.09, 0.095, 0.12), EmberColor=(0.9, 0.85, 0.6)), s=dict(EmberStrength=2.0)),
        stone=dict(v=dict(BaseColor=(0.11, 0.12, 0.16), BaseColor2=(0.24, 0.26, 0.32), SootColor=(0.015, 0.017, 0.025), EmberColor=(0.95, 0.85, 0.55)), s=dict(EmberStrength=8.0, Roughness=0.7)),
        dark=dict(v=dict(BaseColor=(0.06, 0.065, 0.09), BaseColor2=(0.13, 0.14, 0.18), SootColor=(0.01, 0.012, 0.02), EmberColor=(0.95, 0.85, 0.55)), s=dict(EmberStrength=8.0, Roughness=0.8)),
        wood=dict(v=dict(BaseColor=(0.08, 0.07, 0.06), BaseColor2=(0.20, 0.18, 0.15), SootColor=(0.02, 0.02, 0.02), EmberColor=(0.9, 0.8, 0.5)), s=dict(EmberStrength=0.0, Roughness=0.8)),
        glow=dict(v=dict(Color=(0.85, 0.9, 1.0)), s=dict(Strength=10.0, Pulse=0.2)),
        special=dict(v=dict(BaseColor=(0.20, 0.21, 0.25), BaseColor2=(0.42, 0.44, 0.50), SootColor=(0.04, 0.04, 0.05), EmberColor=(0.95, 0.85, 0.55)), s=dict(EmberStrength=6.0, Roughness=0.6)),
        water=dict(v=dict(WaterColor=(0.01, 0.015, 0.03)), s={}),
        beam=dict(v=dict(Color=(0.75, 0.85, 1.0)), s=dict(Strength=2.6)),
    ),
    "Dawn": dict(
        terrain=dict(v=dict(AshColor=(0.09, 0.07, 0.09), AshColor2=(0.20, 0.14, 0.13), RockColor=(0.12, 0.09, 0.10), RoadColor=(0.20, 0.16, 0.15), EmberColor=(1.0, 0.7, 0.35)), s=dict(EmberStrength=2.0)),
        stone=dict(v=dict(BaseColor=(0.22, 0.19, 0.20), BaseColor2=(0.42, 0.36, 0.35), SootColor=(0.06, 0.05, 0.06), EmberColor=(1.0, 0.75, 0.4)), s=dict(EmberStrength=6.0, Roughness=0.8)),
        dark=dict(v=dict(BaseColor=(0.12, 0.10, 0.11), BaseColor2=(0.26, 0.22, 0.22), SootColor=(0.04, 0.035, 0.04), EmberColor=(1.0, 0.75, 0.4)), s=dict(EmberStrength=6.0, Roughness=0.85)),
        wood=dict(v=dict(BaseColor=(0.20, 0.15, 0.12), BaseColor2=(0.40, 0.30, 0.25), SootColor=(0.05, 0.04, 0.04), EmberColor=(1.0, 0.7, 0.4)), s=dict(EmberStrength=0.0, Roughness=0.8)),
        glow=dict(v=dict(Color=(1.0, 0.8, 0.5)), s=dict(Strength=9.0, Pulse=0.15)),
        special=dict(v=dict(BaseColor=(0.35, 0.30, 0.28), BaseColor2=(0.7, 0.6, 0.5), SootColor=(0.08, 0.07, 0.07), EmberColor=(1.0, 0.8, 0.5)), s=dict(EmberStrength=10.0, Roughness=0.6)),
        water=dict(v=dict(WaterColor=(0.16, 0.10, 0.12)), s={}),
        beam=dict(v=dict(Color=(1.0, 0.75, 0.4)), s=dict(Strength=1.6)),
    ),
}
SLOTS = [("Terrain", "terrain", "M_DBD_Terrain"), ("Stone", "stone", "M_DBD_Structure"), ("DarkStone", "dark", "M_DBD_Structure"), ("Wood", "wood", "M_DBD_Structure"),
         ("Ember", "glow", "M_DBD_Emissive"), ("Statue", "special", "M_DBD_Structure"), ("Water", "water", "M_DBD_Water"), ("Beam", "beam", "M_DBD_Beam")]
SLOT_NAMES = {"Veil": ["Terrain", "Stone", "DarkStone", "Wood", "Glow", "Canopy", "Water", "Beam"]}


# What each structure slot is made of (PRESENTATION.md section 4): the texture set and how many cm one tile covers.
SURFACES = {"stone": ("Masonry", 300.0), "dark": ("Concrete", 400.0), "wood": ("Bark", 250.0), "special": ("Rock", 350.0)}
SURFACE_OVERRIDES = {("Veil", "special"): ("Ash", 180.0)}     # Veilwood's canopy: a fine grain, not stone


def region_instances():
    for region, pal in PALETTES.items():
        names = SLOT_NAMES.get(region)
        for i, (slot, key, parent) in enumerate(SLOTS):
            nm = names[i] if names else slot
            d = pal[key]
            scalars = dict(d["s"])
            textures = None
            if key in SURFACES:
                surface, scale = SURFACE_OVERRIDES.get((region, key), SURFACES[key])
                textures = {"PatternColor": "T_DBD_%s_D" % surface, "PatternNormal": "T_DBD_%s_N" % surface, "PatternMasks": "T_DBD_%s_M" % surface}
                scalars["PatternScale"] = scale
            instance("MI_%s_%s" % (region, nm), parent, {k: tuple(v) + (1,) for k, v in d["v"].items()}, scalars, textures)


def main():
    import os
    if not eal.does_directory_exist(PATH):
        eal.make_directory(PATH)
    # DBD_MAT_ONLY=restore rebuilds just that material and leaves everything else alone.
    only = os.environ.get("DBD_MAT_ONLY")
    if only in ("restore", "cracks", "smoke", "pulse", "instances"):
        if only == "instances":
            region_instances()
            log("instances done")
            open("D:/DawnBeyondDeath/Tools/world/_last_materials.txt", "w").write("\n".join(LOG))
            return
        fn = {"restore": build_restore, "cracks": build_cracks, "smoke": build_smoke, "pulse": build_pulse_sprite}[only]
        fn()
        log("built " + fn.__name__)
        open("D:/DawnBeyondDeath/Tools/world/_last_materials.txt", "w").write("\n".join(LOG))
        return
    for fn in (build_terrain, build_structure, build_emissive, build_sky, build_particle, build_water, build_beam, build_restore, build_cracks, build_smoke):
        try:
            fn()
            log("built " + fn.__name__)
        except Exception as e:
            log("FAILED %s: %s" % (fn.__name__, e))
            raise
    region_instances()
    log("instances done")
    open("D:/DawnBeyondDeath/Tools/world/_last_materials.txt", "w").write("\n".join(LOG))


main()
