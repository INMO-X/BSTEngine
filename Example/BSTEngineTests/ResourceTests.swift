import XCTest
import BSTEngine

final class ResourceTests: XCTestCase {
    func testCalibrationFilesAreInTheVendorBundle() {
        XCTAssertEqual(BSTBundledResources.missingFileNames(), [])
    }
}
