import UIKit
import BSTEngine

final class ViewController: UIViewController {
    private let label = UILabel()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "BSTEngine"
        view.backgroundColor = .systemBackground
        let missing = BSTBundledResources.missingFileNames()
        label.numberOfLines = 0
        label.text = missing.isEmpty
            ? "VideoProcessSDKResources.bundle 里的 2K/4K 标定文件齐全"
            : "缺少：\(missing.joined(separator: ", "))"
        label.translatesAutoresizingMaskIntoConstraints = false
        view.addSubview(label)
        NSLayoutConstraint.activate([
            label.topAnchor.constraint(equalTo: view.safeAreaLayoutGuide.topAnchor, constant: 24),
            label.leadingAnchor.constraint(equalTo: view.layoutMarginsGuide.leadingAnchor),
            label.trailingAnchor.constraint(equalTo: view.layoutMarginsGuide.trailingAnchor)
        ])
    }
}
