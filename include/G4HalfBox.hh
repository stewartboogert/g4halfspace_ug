#ifndef G4_HALF_BOX
#define G4_HALF_BOX

#include "G4HalfSurface.hh"

class G4HalfBox : public G4HalfSurface
{
    using G4HalfSurface::Transform; // Doesn't allow users to end up using the parent Transform

public:
    G4HalfBox();
    ~G4HalfBox() override = default;

    G4double ImplicitFunction(const G4ThreeVector &p) const override;

    std::vector<G4ThreeVector> RayIntersection(const G4ThreeVector &p, const G4ThreeVector &v) const override;

    G4double DistanceToSurface(const G4ThreeVector &p) const override;
    G4double DistanceToSurface(const G4ThreeVector &p, const G4ThreeVector &v) const override;

    void GetExtent(G4ThreeVector& maxBounds, G4ThreeVector& minBounds, const G4ThreeVector& boundLimit) const override;

    G4ThreeVector SurfaceNormal(const G4ThreeVector &p) const override;
    G4ThreeVector ClosestSurfacePoint(const G4ThreeVector &p) const override;

    void Transform(const G4AffineTransform& t) override;
    G4HalfSurface* CopyTransform(const G4AffineTransform& t) const override;
    std::ostream& StreamInfo(std::ostream&) const override;

    G4SurfaceMeshCGAL* GetSurfaceMesh() override;
};

#endif