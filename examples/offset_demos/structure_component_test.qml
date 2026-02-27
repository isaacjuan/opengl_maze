Structure {
    id: "component_demo"
    
    Floor {
        id: "floor"
        x: 10
        y: 10
        baseZ: 0
        width: 20
        length: 20
        thickness: 0.1
    }
    
    // Instance 1: Normal
    TBeam {
        id: "tbeam1"
        x: 0
        y: 0
    }
    
    // Instance 1: displaced (and mirrored if requested)
    TBeam {
        id: "tbeam2"
        x: 0
        y: 17.8
        //rotZ: 90
        //scaleX: -1
        mirrorY: true
    }
    
    Camera {
        x: 29.6204
        y: 12.1356
        z: 16.1513
        yaw: -172.059
        pitch: -33.4188
    }
    
    
    Sun {
        elevation: 60
        azimuth: 135
    }
    
    Environment {
        ambientBaseStrength: 0.4
        skyLightBase: 0.3
        shadowStrength: 0.5
    }
}
